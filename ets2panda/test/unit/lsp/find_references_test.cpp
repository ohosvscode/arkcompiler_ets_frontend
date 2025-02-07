#include <gtest/gtest.h>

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

    vector<std::string> fileNames;
    vector<std::string> fileContents;

    // Create the file where the token that will searched is located
    fileNames.push_back("firstFile.sts");
    fileContents.push_back("export function abc(x: number) {\nconsole.println(x);\n}\nexport function dummy(x: number): void {}\n");
    const size_t firstFileOffset = 71;
    const size_t firstFileLine = 3;
    vector<SourcePosition> tokenPositions = {SourcePosition{firstFileOffset, firstFileLine}};

    // Create a file to search the token in
    fileNames.push_back("secondFile.sts");
    fileContents.push_back("import { dummy } from \"./firstFile.sts\";\n\ndummy(123);\ndummy(1992);\n");
    vector<SourcePosition> secondFilePositions;
    const size_t secondFileOffset1 = 42;
    const size_t secondFileLine1 = 2;
    secondFilePositions.push_back(SourcePosition{secondFileOffset1, secondFileLine1});
    const size_t secondFileOffset2 = 54;
    const size_t secondFileLine2 = 3;
    secondFilePositions.push_back(SourcePosition{secondFileOffset2, secondFileLine2});

    auto filePaths = CreateTempFile(fileNames, fileContents);
    const int expectedFileCount = 2;
    ASSERT_EQ(filePaths.size(), expectedFileCount);

    auto firstFile = SourceFile{filePaths[0], fileContents[0]};
    auto secondFile = SourceFile{filePaths[1], fileContents[1]};

    auto res = findFunctionReferences({firstFile, secondFile}, secondFile, secondFileOffset1);
    (void)res;
    for(auto entry: res) {
        auto fpath = entry.first;
        for(auto pos: entry.second) {
            printf("Found ref in %s at index %ld, line %ld\n", fpath.c_str(), pos.index, pos.line);
        }
    }

    auto isSamePos = [](SourcePosition p1, SourcePosition p2) {
        return p1.index == p2.index && p1.line == p2.line;
    };
    (void)isSamePos;
}
