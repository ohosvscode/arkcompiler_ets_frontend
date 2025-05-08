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
    // for (auto const &sp : sourcePaths_) {
    //     ostr << sp << std::endl;
    // }
    std::string JSON_TAB = "  ";
    ostr << "{\n";

    ostr << JSON_TAB << "\"dependencies\": {\n";
    bool isFirst = true;
    for (auto [file, deps] : fileDirectDependencies_) {
        if (!isFirst) {
            ostr << ",\n";
        } else {
            isFirst = false;
        }
        ostr << JSON_TAB << JSON_TAB << "\"" << file << "\": [";
        bool isFirst2 = true;
        for (auto dep : deps) {
            if (!isFirst2) {
                ostr << ", ";
            } else {
                isFirst2 = false;
            }
            ostr <<  "\"" << dep << "\"";
        }
        ostr << "]";
    }
    ostr << "\n" << JSON_TAB << "},\n";


    ostr << JSON_TAB << "\"dependants\": {\n";
    isFirst = true;
    for (auto [file, deps] : fileDirectDependants_) {
        if (!isFirst) {
            ostr << ",\n";
        } else {
            isFirst = false;
        }
        ostr << JSON_TAB << JSON_TAB << "\"" << file << "\": [";
        bool isFirst2 = true;
        for (auto dep : deps) {
            if (!isFirst2) {
                ostr << ", ";
            } else {
                isFirst2 = false;
            }
            ostr <<  "\"" << dep << "\"";
        }
        ostr << "]";
    }
    ostr << "\n" << JSON_TAB << "}\n";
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

std::unordered_map<std::string, std::set<std::string>> DepAnalyzer::AnalyzeDepsForMultiFiles(const char *exec,
    std::vector<std::string> &fileList, std::string &arktsconfig)
{
    std::unordered_set<std::string> ParsedFileList;
    std::queue<std::string> ParseFileList;
    for (auto &file : fileList) {
        ParseFileList.push(file);
    }
    const auto *impl = es2panda_GetImpl(ES2PANDA_LIB_VERSION);
    impl->MemInitialize();

    while (!ParseFileList.empty()) {
        auto file = ParseFileList.front();
        ParseFileList.pop();

        es2panda_Config *cfg = nullptr;
        if (!arktsconfig.empty()) {
            const char *args[] = {exec, file.c_str(), arktsconfig.c_str()};
            cfg = impl->CreateConfig(sizeof(args)/sizeof(char *), args);
        } else {
            const char *args[] = {exec, file.c_str()};
            cfg = impl->CreateConfig(sizeof(args)/sizeof(char *), args);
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
            std::abort();
        }

        ark::es2panda::parser::Program * mainProgram = ctxImpl->parserProgram;
        std::string mainProgramAbsPath = std::string {mainProgram->AbsoluteName()};
        
        ParsedFileList.insert(mainProgramAbsPath);
        for (auto &[_, progs] : mainProgram->DirectExternalSources()) {
            for (auto prog : progs) {
                auto progAbsPath = std::string {prog->AbsoluteName()};
                fileDirectDependencies_[mainProgramAbsPath].insert(progAbsPath);
                fileDirectDependants_[progAbsPath].insert(mainProgramAbsPath);
                if (ParsedFileList.count(progAbsPath) == 0) {
                    ParseFileList.push(progAbsPath);
                }
            }
        }
    
        impl->DestroyContext(ctx);
        impl->DestroyConfig(cfg);
    }
    impl->MemFinalize();
    return fileDirectDependencies_;
}

static void AddFileList(std::string &fileListPath, std::vector<std::string> &fileList)
{
    std::ifstream inFile(fileListPath);
    if (!inFile.is_open()) {
        std::cerr << "Error when opening a file " << fileListPath << std::endl;
        return;
    }
    std::string line;
    while(getline(inFile, line)) {
        if (!line.empty()) {
            fileList.emplace_back(line);
        }
    }
}


int DepAnalyzer::AnalyzeDeps(int argc, const char **argv)
{
    int minArgCount = 2;
    if (argc < minArgCount) {
        std::cout << "No file has been entered for analysis" << std::endl;
        return 1;
    }

    // if (argc > minArgCount) {
        std::string arktsconfig = "";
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
        // for (auto [file, deps] : fileDeps) {
        //     std::cout << file << ": ";
        //     std::cout << "[ ";
        //     for (auto dep : deps) {
        //         std::cout << dep << ", ";
        //     }
        //     std::cout << "]\n";
        // }
        return 0;
    // }

    // const auto *impl = es2panda_GetImpl(ES2PANDA_LIB_VERSION);
    // auto *cfg = impl->CreateConfig(argc, argv);
    // if (cfg == nullptr) {
    //     return 1;
    // }
    // auto *cfgImpl = reinterpret_cast<ark::es2panda::public_lib::ConfigImpl *>(cfg);
    // auto parserInputCStr = cfgImpl->options->CStrParserInputContents().first;

    // es2panda_Context *ctx =
    //     impl->CreateContextFromString(cfg, parserInputCStr, cfgImpl->options->SourceFileName().c_str());
    // auto *ctxImpl = reinterpret_cast<ark::es2panda::public_lib::Context *>(ctx);
    // ctxImpl->parser->SetParserStatus(ark::es2panda::parser::ParserStatus::DEPENDENCY_ANALYZER_MODE);
    // impl->ProceedToState(ctx, ES2PANDA_STATE_PARSED);

    // if (ctxImpl->state == ES2PANDA_STATE_ERROR) {
    //     std::cout << ctxImpl->errorMessage << std::endl;
    //     return 1;
    // }

    // auto *parser = reinterpret_cast<ark::es2panda::parser::ETSParser *>(ctxImpl->parser);
    // AddImports(parser);

    // impl->DestroyContext(ctx);
    // impl->DestroyConfig(cfg);
    // return 0;
}