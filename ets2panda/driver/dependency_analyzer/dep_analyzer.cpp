/*
 * Copyright (c) 2024-2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "dep_analyzer.h"
#include <chrono>

std::string escapeBackslashes(const std::string& path) {
    std::string result;
    for (char c : path) {
        if (c == '\\') {
            result += "\\\\";
        } else {
            result += c;
        }
    }
    return result;
}

void DepAnalyzer::Dump(std::string &outFilePath)
{
    std::ofstream outFile(outFilePath);
    if (!outFile) {
        std::cerr << "Error when opening a file " << outFilePath << std::endl;
        return;
    }

    Dump(outFile);

    outFile.close();
}

void DepAnalyzer::Dump(std::ostream &ostr)
{
    std::string jsonTab = "  ";
    ostr << "{\n";

    ostr << jsonTab << "\"dependencies\": {\n";
    bool isFirst = true;
    for (auto [file, deps] : fileDirectDependencies_) {
        if (!isFirst) {
            ostr << ",\n";
        } else {
            isFirst = false;
        }
        ostr << jsonTab << jsonTab << "\"" << escapeBackslashes(file) << "\": [";
        bool isFirst2 = true;
        for (auto const &dep : deps) {
            if (!isFirst2) {
                ostr << ", ";
            } else {
                isFirst2 = false;
            }
            ostr << "\"" << escapeBackslashes(dep) << "\"";
        }
        ostr << "]";
    }
    ostr << "\n" << jsonTab << "},\n";

    ostr << jsonTab << "\"dependants\": {\n";
    isFirst = true;
    for (auto [file, deps] : fileDirectDependants_) {
        if (!isFirst) {
            ostr << ",\n";
        } else {
            isFirst = false;
        }
        ostr << jsonTab << jsonTab << "\"" << escapeBackslashes(file) << "\": [";
        bool isFirst2 = true;
        for (auto const &dep : deps) {
            if (!isFirst2) {
                ostr << ", ";
            } else {
                isFirst2 = false;
            }
            ostr << "\"" << escapeBackslashes(dep) << "\"";
        }
        ostr << "]";
    }
    ostr << "\n" << jsonTab << "}\n";
    ostr << "}";
}

void DepAnalyzer::AddImports(ark::es2panda::parser::ETSParser *parser)
{
    ark::es2panda::util::StringView firstSourceFilePath = parser->GetGlobalProgramAbsName();
    sourcePaths_.emplace_back(std::string(firstSourceFilePath));

    ark::es2panda::util::ImportPathManager *manager = parser->GetImportPathManager();
    auto &parseList = manager->ParseList();

    for (auto &pl : parseList) {
        sourcePaths_.emplace_back(std::string(pl.importData.resolvedSource));
    }
}

std::map<std::string, std::set<std::string>> DepAnalyzer::AnalyzeDepsForMultiFiles(
    const char *exec, std::vector<std::string> &fileList, std::string &arktsconfig)
{
    std::set<std::string> parsedFileList;
    std::queue<std::string> parseFileList;
    for (auto &file : fileList) {
        parseFileList.push(file);
    }
    const auto *impl = es2panda_GetImpl(ES2PANDA_LIB_VERSION);
    impl->MemInitialize();

    while (!parseFileList.empty()) {
        auto file = parseFileList.front();
        parseFileList.pop();

        es2panda_Config *cfg = nullptr;
        if (!arktsconfig.empty()) {
            // NOLINTNEXTLINE
            const char *args[] = {exec, file.c_str(), arktsconfig.c_str()};
            cfg = impl->CreateConfig(sizeof(args) / sizeof(char *), args);
        } else {
            // NOLINTNEXTLINE
            const char *args[] = {exec, file.c_str()};
            cfg = impl->CreateConfig(sizeof(args) / sizeof(char *), args);
        }

        if (cfg == nullptr) {
            std::cerr << "Failed to create config" << std::endl;
            std::abort();
        }
        auto *cfgImpl = reinterpret_cast<ark::es2panda::public_lib::ConfigImpl *>(cfg);
        auto parserInputCStr = cfgImpl->options->CStrParserInputContents().first;

        es2panda_Context *ctx =
            impl->CreateContextFromString(cfg, parserInputCStr, cfgImpl->options->SourceFileName().c_str());
        auto *ctxImpl = reinterpret_cast<ark::es2panda::public_lib::Context *>(ctx);
        impl->ProceedToState(ctx, ES2PANDA_STATE_PARSED);

        if (ctxImpl->state == ES2PANDA_STATE_ERROR) {
            std::cout << "Parse Failed: "<< ctxImpl->errorMessage << std::endl;
            delete cfgImpl->options;
            delete cfgImpl->diagnosticEngine;
            delete cfgImpl;
            std::abort();
        }

        ark::es2panda::parser::Program *mainProgram = ctxImpl->parserProgram;
        std::string mainProgramAbsPath = std::string {mainProgram->AbsoluteName()};
        // std::cout << "mainProgramAbsPath: " << mainProgramAbsPath << std::endl;
        
        parsedFileList.insert(mainProgramAbsPath);
        MergeFileDeps(mainProgram);

        // for (auto &[_, progs] : mainProgram->DirectExternalSources()) {
        //     for (auto prog : progs) {
        //         auto progAbsPath = std::string {prog->AbsoluteName()};
        //         fileDirectDependencies_[mainProgramAbsPath].insert(progAbsPath);
        //         fileDirectDependants_[progAbsPath].insert(mainProgramAbsPath);

        //         if (ParsedFileList.count(progAbsPath) == 0) {
        //             std::cout << "push file: " << progAbsPath << std::endl;
        //             ParseFileList.push(progAbsPath);
        //             // parseFileSet.insert(progAbsPath);
        //         }
        //     }
        // }
    
        impl->DestroyContext(ctx);
        impl->DestroyConfig(cfg);
    }
    impl->MemFinalize();
    return fileDirectDependencies_;
}

void DepAnalyzer::MergeFileDeps(ark::es2panda::parser::Program *mainProgram) {
    for (const auto& [key, valueSet] : mainProgram->GetFileDependencies()) {
        fileDirectDependencies_[key].insert(valueSet.begin(), valueSet.end());
    }

    for (const auto& [key, valueSet] : mainProgram->GetFileDependants()) {
        fileDirectDependants_[key].insert(valueSet.begin(), valueSet.end());
    }
}

static void AddFileList(std::string &fileListPath, std::vector<std::string> &fileList)
{
    std::ifstream inFile(fileListPath);
    if (!inFile.is_open()) {
        std::cerr << "Error when opening a file " << fileListPath << std::endl;
        return;
    }
    std::string line;
    while (getline(inFile, line)) {
        if (!line.empty()) {
            fileList.emplace_back(line);
        }
    }
}

int DepAnalyzer::AnalyzeDeps(int argc, const char **argv)
{
    // NOLINTBEGIN
    int minArgCount = 2;
    if (argc < minArgCount) {
        std::cout << "No file has been entered for analysis" << std::endl;
        return 1;
    }

    std::string arktsconfig;
    std::vector<std::string> fileList;
    for (int i = 1; i < argc; i++) {
        if (std::strncmp(argv[i], "--arktsconfig=", std::strlen("--arktsconfig=")) == 0) {
            arktsconfig = argv[i];
            continue;
        }

        if (std::strncmp(argv[i], "@", std::strlen("@")) == 0) {
            std::string arg = argv[i];
            std::string fileListPath = arg.substr(std::strlen("@"));
            AddFileList(fileListPath, fileList);
            continue;
        }
        fileList.emplace_back(argv[i]);
    }
    AnalyzeDepsForMultiFiles(argv[0], fileList, arktsconfig);
    return 0;
    // NOLINTEND
}