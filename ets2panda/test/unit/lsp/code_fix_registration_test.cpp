#include "lsp/include/code_fixes/code_fix_types.h"
#include "lsp/include/code_fix_provider.h"
#include "lsp/include/types.h"
#include "gtest/gtest.h"
#include "lsp_api_test.h"

using namespace ark::es2panda::lsp;

class LSPCodeFixProvider : public LSPAPITests {};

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
    ark::es2panda::lsp::Initializer initializer;
    auto ctx = initializer.CreateContext("sameLineTest.ets", ES2PANDA_STATE_CHECKED, "let x = 10;");
    TextChangesContext textChangesContext = {{}, formatting, prefs};
    textChangesContext.host = LanguageServiceHost {};
    textChangesContext.preferences = prefs;
    CodeFixContextBase base {textChangesContext, ctx, cancel};
    CodeFixContext context {base, 222, {0, 1}};
    std::vector<CodeFixAction> actions = CodeFixProvider::Instance().GetFixes(context);
}