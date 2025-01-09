#ifndef LANGUAGESERVER_DIAGNOSTIC_H
#define LANGUAGESERVER_DIAGNOSTIC_H
#include "location.h"
#include "position.h"
#include "range.h"
#include "parser/program/program.h"


namespace ark::es2panda::demo {

enum class DiagnosticSeverity { Error = 1, Warning = 2, Information = 3, Hint = 4 };

enum class DiagnosticTag { Unnecessary = 1, Deprecated = 2 };

class CodeDescription {
public:
    CodeDescription(const std::string &href = "") : href_(href) {}

    void print() const
    {
        std::cout << "Code Description: " << href_ << "\n";
    }

    std::string getHref() const
    {
        return href_;
    }

private:
    std::string href_;
};

class DiagnosticRelatedInformation {
public:
    DiagnosticRelatedInformation(const Location &location = Location(), const std::string &message = "")
        : location_(location), message_(message)
    {
    }

    void print() const
    {
        std::cout << "Related Info Message: " << message_ << "\n";
        location_.print();
    }

    Location getLocation() const
    {
        return location_;
    }

    std::string getMessage() const
    {
        return message_;
    }

private:
    Location location_;
    std::string message_;
};

class Diagnostic {
public:
    Diagnostic(const Range &range, std::optional<DiagnosticSeverity> severity,
               const std::optional<std::variant<int, std::string>> &code, const std::string &message,
               const std::optional<CodeDescription> &codeDescription = std::nullopt,
               const std::optional<std::string> &source = std::nullopt,
               const std::optional<std::vector<DiagnosticTag>> &tags = std::nullopt,
               const std::optional<std::vector<DiagnosticRelatedInformation>> &relatedInformation = std::nullopt,
               const std::optional<std::variant<int, std::string>> &data = std::nullopt)
        : range_(range),
          severity_(severity),
          code_(code),
          codeDescription_(codeDescription),
          source_(source),
          message_(message),
          tags_(tags),
          relatedInformation_(relatedInformation),
          data_(data)
    {
    }

    void print() const
    {
        std::cout << "Diagnostic Message: " << message_ << "\n";
        range_.print();
        if (severity_)
            std::cout << "Severity: " << static_cast<int>(*severity_) << "\n";
        if (code_) {
            std::cout << "Code: ";
            std::visit([](auto &&arg) { std::cout << arg << "\n"; }, *code_);
        }
        if (codeDescription_) {
            std::cout << "Code Description: " << codeDescription_->getHref() << "\n";
        }
        if (source_)
            std::cout << "Source: " << *source_ << "\n";
        if (tags_)
            std::cout << "Tags: " << tags_->size() << " tag(s)\n";
        if (relatedInformation_) {
            std::cout << "Related Information: " << relatedInformation_->size() << " item(s)\n";
            for (const auto &info : *relatedInformation_) {
                std::cout << "  - Message: " << info.getMessage() << "\n";
                info.getLocation().print();
            }
        }
        if (data_)
            std::cout << "Data: " << "\n";
    }

    // Getter for range
    const Range &getRange() const
    {
        return range_;
    }

    // Getter for severity
    std::optional<DiagnosticSeverity> getSeverity() const
    {
        return severity_;
    }

    // Getter for code
    const std::optional<std::variant<int, std::string>> &getCode() const
    {
        return code_;
    }

    // Getter for codeDescription
    const std::optional<CodeDescription> &getCodeDescription() const
    {
        return codeDescription_;
    }

    // Getter for source
    const std::optional<std::string> &getSource() const
    {
        return source_;
    }

    // Getter for message
    const std::string &getMessage() const
    {
        return message_;
    }

    // Getter for tags
    const std::optional<std::vector<DiagnosticTag>> &getTags() const
    {
        return tags_;
    }

    // Getter for relatedInformation
    const std::optional<std::vector<DiagnosticRelatedInformation>> &getRelatedInformation() const
    {
        return relatedInformation_;
    }

    // Getter for data
    const std::optional<std::variant<int, std::string>> &getData() const
    {
        return data_;
    }

private:
    Range range_;                                         // The range at which the message applies.
    std::optional<DiagnosticSeverity> severity_;          // The diagnostic's severity.
    std::optional<std::variant<int, std::string>> code_;  // The diagnostic's code.
    std::optional<CodeDescription> codeDescription_;      // The error code description.
    std::optional<std::string> source_;                   // The source of the diagnostic.
    std::string message_;                                 // The diagnostic's message.
    std::optional<std::vector<DiagnosticTag>> tags_;      // Additional metadata about the diagnostic.
    std::optional<std::vector<DiagnosticRelatedInformation>> relatedInformation_;  // Related diagnostics.
    std::optional<std::variant<int, std::string>> data_;                           // Additional data.
};

}  // namespace ark::es2panda::demo

#endif