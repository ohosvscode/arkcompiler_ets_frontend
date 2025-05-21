#include "lsp/include/code_fixes/code_fix_types.h"
#include "lsp/include/code_fix_provider.h"
#include "lsp/include/types.h"
#include "gtest/gtest.h"
#include "lsp_api_test.h"

using namespace ark::es2panda::lsp;

class LSPCodeFixProvider : public LSPAPITests {};

class DummyCodeFixRegistration : public CodeFixRegistration {
public:
    DummyCodeFixRegistration()
    {
        errorCodes = {1001};
        fixIds = {"dummy.fix"};
    }

    std::vector<CodeFixAction> getCodeActions(const CodeFixContext &context) override
    {
        if (context.errorCode != 1001) {
            return {};
        }

        CodeAction action;
        action.description = "Dummy Fix Description";
        action.changes = {FileTextChanges {"dummy.ts", {TextChange {TextSpan {0, 1}, "let"}}}};

        CodeFixAction fixAction;
        fixAction.fixName = "DummyFix";
        fixAction.fixId = "dummy.fix";
        fixAction.description = action.description;
        fixAction.changes = action.changes;

        return {fixAction};
    }

    CombinedCodeActions getAllCodeActions(const CodeFixAllContext &) override
    {
        return CombinedCodeActions {};
    }
};

REGISTER_CODEFIX(DummyCodeFixRegistration, DummyCodeFixRegistration);

TEST_F(LSPCodeFixProvider, RegisterCodeFixMacro_ShouldMakeFixAvailable)
{
    const size_t defaultIndentSize = 4U;
    const std::string defaultNewLine = "\n";

    ark::es2panda::lsp::FormatCodeSettings settings;
    settings.SetIndentSize(defaultIndentSize);
    settings.SetNewLineCharacter(defaultNewLine);
    settings.SetConvertTabsToSpaces(true);

    ark::es2panda::lsp::FormattingContext formatting(ark::es2panda::lsp::FormattingRequestKind::FORMAT_DOCUMENT,
                                                     settings);
    UserPreferences prefs;
    CancellationToken cancel = {10, nullptr};
    TextChangesContext textChangesContext = {{}, formatting, prefs};
    textChangesContext.host = LanguageServiceHost {};
    textChangesContext.preferences = prefs;
    ark::es2panda::lsp::Initializer initializer;
    auto ctx = initializer.CreateContext("dummy.ts", ES2PANDA_STATE_CHECKED, "let x = 1;");

    CodeFixContextBase base {textChangesContext, ctx, cancel};
    CodeFixContext context {base, 1001, {0, 1}};
    std::vector<CodeFixAction> actions = CodeFixProvider::Instance().GetFixes(context);

    ASSERT_EQ(actions.size(), 1u);
    EXPECT_EQ(actions[0].fixName, "DummyFix");
    EXPECT_EQ(actions[0].description, "Dummy Fix Description");
    ASSERT_EQ(actions[0].changes.size(), 1u);
    EXPECT_EQ(actions[0].changes[0].fileName, "dummy.ts");
    ASSERT_EQ(actions[0].changes[0].textChanges.size(), 1u);
    EXPECT_EQ(actions[0].changes[0].textChanges[0].newText, "let");
}