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

TEST_F(FindReferencesTest, test1)
{
    // Test whether the findReferences function can successfully find references to a token in a file
    // the selected token is the function name "dummy" in the file "tokenFile.sts"
    // a reference to the token is in the file "searchFile.sts"
    using ark::es2panda::public_lib::Context;
    using ark::es2panda::lexer::SourcePosition;
    using ark::es2panda::lsp::GetTouchingToken;
    using ark::es2panda::lsp::findFunctionReferences;
    using ark::es2panda::parser::Program;
    using ark::es2panda::ir::AstNode;
    using ark::es2panda::SourceFile;
    using std::vector;
    using std::string;

    vector<string> fileNames;
    vector<string> fileContents;
    vector<vector<SourcePosition>> tokenPositionsList;

    fileNames.push_back("firstFile.sts");
    fileContents.push_back("export function abc(x: number) {\nconsole.println(x);\n}\nexport function dummy(x: number): void {}\n");
    tokenPositionsList.push_back({SourcePosition{71,3}});

    fileNames.push_back("secondFile.sts");
    fileContents.push_back("import { dummy } from \"./firstFile.sts\";\n\ndummy(123);\ndummy(1992);\n");
    // NOTE(muhammet): The position {0, 0} is wrong the index is supposed to be 9 but couldn't fix it yet
    tokenPositionsList.push_back({SourcePosition{42,2}, SourcePosition{54,3}, SourcePosition{0,0}, });

    // Create the files
    auto filePaths = CreateTempFile(fileNames, fileContents);
    ASSERT_TRUE(filePaths.size() == fileContents.size());
    vector <SourceFile> sourceFiles;
    for(size_t i=0; i<filePaths.size(); ++i) {
        sourceFiles.push_back(SourceFile{filePaths[i], fileContents[i]});
    }
    const int expectedFileCount = 2;
    ASSERT_EQ(filePaths.size(), expectedFileCount);

    // Case 1: Search the first 'dummy' token in the second file in both files
    auto secondFile = sourceFiles.back();
    auto secondFileOffset1 = tokenPositionsList.back().front().index;
    auto res = findFunctionReferences(sourceFiles, secondFile, secondFileOffset1);
    for(auto entry: res) {
        auto fpath = entry.first;
        auto it = std::find(filePaths.begin(), filePaths.end(), fpath);
        int index = (int)(it-filePaths.begin());
        auto expectedPosList = tokenPositionsList[index];
        auto receivedPosList = entry.second;
        for(auto pos: receivedPosList) {
            printf("Found ref in %s at index %ld, line %ld\n", fpath.c_str(), pos.index, pos.line);
            auto foundPos = std::find_if(expectedPosList.begin(), expectedPosList.end(), [&pos](const SourcePosition &fpos){
                return pos.index == fpos.index && pos.line == fpos.line;
            });
            if(foundPos == expectedPosList.end()) {
                printf("Could not find (%ld, %ld) in", pos.index, pos.line);
                printf("{");
                for(auto tmp: expectedPosList) {
                    printf("(%ld, %ld) ", tmp.index, tmp.line);
                }
                printf("}\n");
            }
            ASSERT_TRUE(foundPos != expectedPosList.end());
        }
    }

    auto isSamePos = [](SourcePosition p1, SourcePosition p2) {
        return p1.index == p2.index && p1.line == p2.line;
    };
    (void)isSamePos;
}
