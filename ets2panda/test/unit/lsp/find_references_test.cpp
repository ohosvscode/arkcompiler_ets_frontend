#include <gtest/gtest.h>
#include <algorithm>

#include "lsp/include/find_references.h"
#include "es2panda.h"

#include "ir/astNode.h"
#include "parser/program/program.h"
#include "es2panda.h"
#include "public/public.h"
#include "lsp/include/cancellation_token.h"
#include "lsp/include/internal_api.h"

class FindReferencesTest : public testing::Test {
public:
    FindReferencesTest() = default;
    ~FindReferencesTest() override = default;

    NO_COPY_SEMANTIC(FindReferencesTest);
    NO_MOVE_SEMANTIC(FindReferencesTest);

    std::vector<std::string> CreateTempFile(std::vector<std::string> files, std::vector<std::string> texts)
    {
        std::vector<std::string> result = {};
        auto tempDir = testing::TempDir();
        for (size_t i = 0; i < files.size(); i++) {
            auto outPath = tempDir + files[i];
            std::ofstream outStream(outPath);
            if (outStream.fail()) {
                std::cerr << "Failed to open file: " << outPath << std::endl;
                return result;
            }
            outStream << texts[i];
            outStream.close();
            result.push_back(outPath);
        }
        return result;
    }
};

using ark::es2panda::public_lib::Context;
using ark::es2panda::lexer::SourcePosition;
using ark::es2panda::lsp::GetTouchingToken;
using ark::es2panda::lsp::findReferences;
using ark::es2panda::parser::Program;
using ark::es2panda::ir::AstNode;
using ark::es2panda::SourceFile;
using std::vector;
using std::string;

// Simple helper to get the index and line of occurences to a string
static vector<SourcePosition> GetTokenPositions(string source, string token) {
    vector<SourcePosition> res;
    auto findLineNumber = [&source](string::size_type index) {
        string::size_type line = 0;
        for(size_t i=0; i < index && i < source.size(); ++i) {
            if(source[i] == '\n') {
                ++line;
            }
        }
        return line;
    };
    auto pos = source.find(token);
    if(pos != string::npos)
        res.push_back({SourcePosition{pos, findLineNumber(pos)}});
    else {
        return {};
    }
    while (pos != string::npos && pos < source.size())
    {
        pos = source.find(token, pos + 1);
        if(pos == string::npos) {
            break;
        }
        res.push_back({SourcePosition{pos, findLineNumber(pos)}});
    }
    return res;
}

TEST_F(FindReferencesTest, test0) {
    string src = "import { dummy } from \"./firstFile.sts\";\n\ndummy(123);\ndummy(1992);\nabc(3);\nabc(4);abc(5);";
    auto posList = GetTokenPositions(src, "dummy");
    for(auto pos: posList) {
        printf("Index: %ld, Line: %ld\n", pos.index, pos.line);
    }
}

TEST_F(FindReferencesTest, test1)
{
    // Test whether the findReferences function can successfully find references to a token in a file
    // within a list of source files
    vector<string> fileNames;
    vector<string> fileContents;
    auto cancellationToken = ark::es2panda::lsp::CancellationToken(123, nullptr);

    fileNames.push_back("firstFile.sts");
    fileContents.push_back(R"(
        export function abc(x: number): void {
        }

        export function dummy(x: number): void {
        }

        export class Foo {
            name: string = "unassigned";
            x: number = 1;
            y: number = 2;
            z: number = 3;
            constructor(name: string, x: number, y: number, z: number) {
                this.name = name;
                this.x = x;
                this.y = y;
                this.z = z;
            }
        };
    )");

    fileNames.push_back("secondFile.sts");
    fileContents.push_back(R"(
        import { dummy, abc } from "./firstFile.sts";

        dummy(123);
        dummy(1992);
        abc(1);
        abc(2);
    )");

    fileNames.push_back("thirdFile.sts");
    fileContents.push_back(R"(
        import { dummy, abc } from "./firstFile.sts";

        dummy(123);
        dummy(1992);
        abc(3);
        abc(4);
        abc(5);
    )");

    fileNames.push_back("fourthFile.sts");
    fileContents.push_back(R"(
        import { dummy, abc, Foo  } from "./firstFile.sts";

        dummy(4);
        dummy(44);
        abc(5);
        abc(55);
        abc(555);

        let myfoo = new Foo("apples", 1, 2, 3);
        let otherfoo = new Foo("oranges", 4, 5, 6);

        console.log(myfoo)
        console.log(otherfoo)
    )");

    // Create the files
    auto filePaths = CreateTempFile(fileNames, fileContents);
    ASSERT_TRUE(filePaths.size() == fileContents.size());
    vector <SourceFile> sourceFiles;
    for(size_t i=0; i<filePaths.size(); ++i) {
        sourceFiles.push_back(SourceFile{filePaths[i], fileContents[i]});
    }
    const int expectedFileCount = (int)fileNames.size();
    ASSERT_EQ(filePaths.size(), expectedFileCount);

    auto getExpectedRefMap = [&sourceFiles](string token) {
        FileRefMap expected;
        for(auto src: sourceFiles) {
            auto filePath = string{src.filePath};
            auto fileContent = string{src.source};
            auto posList = GetTokenPositions(fileContent, token);
            expected.insert({filePath, posList});
            printf("Expected positions for %s in %s\n", token.c_str(), filePath.c_str());
            for(auto pos: posList) {
                printf("(%ld, %ld) ", pos.index, pos.line);
            }
            printf("\n");
        }
        return expected;
    };

    int nCase = 1;
    auto testCase = [&nCase, &sourceFiles, &getExpectedRefMap, &cancellationToken](SourceFile selectedFile, string token, int tokenIndex)
    {
        printf("\nTEST CASE: %d Token: \"%s\" NToken: %d File: %s\n", nCase++, token.c_str(), tokenIndex, string{selectedFile.filePath}.c_str());
        auto expectedRefMap = getExpectedRefMap(token);
        auto posListSelectedFile = expectedRefMap[string{selectedFile.filePath}];
        auto selectedTokenPos = posListSelectedFile[tokenIndex].index;
        auto res = findReferences(&cancellationToken, sourceFiles, selectedFile, selectedTokenPos);

        ASSERT_EQ(res.size(), expectedRefMap.size());

        for(auto entry: res) {
            auto fp = entry.first;
            auto posList = entry.second;
            auto expectedPosList = expectedRefMap[fp];

            printf("%s\n", fp.c_str());
            printf("Result\n");
            for(auto pos: posList) {
                printf("(%ld, %ld) ", pos.index, pos.line);
            }
            printf("\n");
            printf("Expected\n");
            for(auto pos: expectedPosList) {
                printf("(%ld, %ld) ", pos.index, pos.line);
            }
            printf("\n");
            
            ASSERT_EQ(posList.size(), expectedPosList.size());
            for(auto pos: posList) {
                // NOTE(muhammet): This is a buggy case, the identifier for import name specifiers returns the wrong index
                // once the bug is gone we shouldn't skip them anymore
                auto found = std::find_if(expectedPosList.begin(), expectedPosList.end(), [&pos](const SourcePosition &epos) {
                    return epos.index == pos.index && epos.line == pos.line;
                });
                ASSERT_NE(found, expectedPosList.end());
            }
        }
    };

    // Case 1: Search for the first occurance of "abc" within "firstFile.sts" which is a method definition
    testCase(sourceFiles[0], "abc", 0);

    // Case 2: Search for the first occurance of "dummy" within "firstFile.sts" which is a method definition
    testCase(sourceFiles[0], "dummy", 0);

    // Case 3: Search for the first occurance of "abc" within "secondFile.sts" which is an import specifier
    testCase(sourceFiles[1], "abc", 0);

    // Case 4: Search for the second occurance of "abc" within "secondFile.sts" which is a function call expression
    testCase(sourceFiles[1], "abc", 1);

    // Case 5: Search for the second occurance of "dummy" within "secondFile.sts" which is a function call expression
    testCase(sourceFiles[1], "dummy", 1);

    // Case 5: Search for the second occurance of "abc" within "thirdFile.sts" which is a function call expression
    testCase(sourceFiles[2], "abc", 1);

    // Case 6: Search for the third occurance of "abc" within "thirdFile.sts" which is a function call expression
    testCase(sourceFiles[2], "abc", 2);

    // Case 7: Search for the first occurance of "myfoo" within "fourthFile.sts" which is a variable definition
    testCase(sourceFiles.back(), "myfoo", 0);

    // Case 8: Search for the first occurance of "Foo" within "fourthFile.sts" which is a class instance creation
    testCase(sourceFiles.back(), "Foo", 0);
}
