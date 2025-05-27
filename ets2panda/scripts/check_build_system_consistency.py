import os
import re
import fnmatch
from pathlib import Path

def parse_cmake_file_list(text, patterns):
    file_list = []
    file_dict = {}
    for match in re.finditer(r'([^\'"]*\.[a-zA-Z]+)', text):
        filename = match.group(0)
        filename = filename.split('\n')

        for file in filename:
            if(file.endswith(patterns)):
                file_list.append(file.strip().split('/')[-1])
                file_dict[file.strip().split('/')[-1]] = file.strip()
    return file_list, file_dict

def parse_gn_file_list(text, patterns):
    file_list = []
    file_dict = {}
    for match in re.finditer(r'[\"]([^\'"]*\.[a-zA-Z]+)[\"]', text):
        filename = match.group(1)
        if any(fnmatch.fnmatch(filename, pat) for pat in patterns):
            file_list.append(os.path.basename(filename))
            file_dict[os.path.basename(filename)] = filename
    return file_list, file_dict

def parse_cmake(file_path):
    patterns = ('.cpp')
    sources = []
    sources_dict = {}

    with open(file_path, 'r') as f:
        content = f.read() 
        for match in re.finditer(r'set\s*\(\s*\w+\s+(.*?)\s*\)', content, re.DOTALL):
            files, files_dict = parse_cmake_file_list(match.group(1), patterns)
            for file in files:
                if file.endswith('.cpp'):
                    sources.append(file)
                    sources_dict[file] = files_dict[file]
    return sources, sources_dict

def parse_public_cmake(file_path):
    patterns = ('.h', '.yaml')
    headers, yamls = [], []
    headers_dict, yamls_dict = {}, {}
    
    with open(file_path, 'r') as f:
        content = f.read()
        for match in re.finditer(r'set\s*\(\s*\w+\s+(.*?)\s*\)', content, re.DOTALL):
            files, files_dict = parse_cmake_file_list(match.group(1), patterns)
            for file in files:
                if file.endswith('.h'):
                    headers.append(file)
                    headers_dict[file] = files_dict[file]
                elif file.endswith('.yaml'):
                    yamls.append(file)
                    yamls_dict[file] = files_dict[file]         
    return headers, yamls, headers_dict, yamls_dict

def parse_gn(file_path):
    patterns = ['*.cpp', '*.h', '*.yaml']
    sources, headers, yamls = [], [], []
    sources_dict, headers_dict, yamls_dict = {}, {}, {}
    
    with open(file_path, 'r') as f:
        content = f.read()
        for match in re.finditer(r'(libes2panda_sources|HEADERS_TO_BE_PARSED|ES2PANDA_API_GENERATED|ES2PANDA_API|generated_headers)\s*=\s*\[(.*?)\]', content, re.DOTALL):
            files, files_dict = parse_gn_file_list(match.group(2), patterns)
            for file in files:
                if file.endswith('.cpp'):
                    sources.append(file)
                    sources_dict[file] = files_dict[file]
                elif file.endswith('.h'):
                    headers.append(file)
                    headers_dict[file] = files_dict[file]
                elif file.endswith('.yaml'):
                    yamls.append(file)
                    yamls_dict[file] = files_dict[file]
    return sources, sources_dict, headers, headers_dict, yamls, yamls_dict

def compare_file_lists(cmake_files, cmake_files_dict, gn_files, gn_files_dict, file_type):
    cmake_set = set(cmake_files)
    gn_set = set(gn_files)
    
    only_in_cmake = cmake_set - gn_set
    only_in_gn = gn_set - cmake_set
    
    if only_in_cmake:
        only_in_cmake_path = []
        for file in only_in_cmake:
            only_in_cmake_path.append(cmake_files_dict[file])
        print(f"{file_type} only exist in CMake file:", sorted(only_in_cmake_path))
    if only_in_gn:
        only_in_gn_path = []
        for file in only_in_gn:
            only_in_gn_path.append(gn_files_dict[file])
        print(f"{file_type} only exist in GN file:", sorted(only_in_gn_path))
    
    return len(only_in_cmake) == 0 and len(only_in_gn) == 0

def main():
    current_dir = os.path.dirname(os.path.abspath(__file__))
    cmake_dir = os.path.join(current_dir, '../../../tools/es2panda/CMakeLists.txt')
    public_cmake_dir = os.path.join(cmake_dir, '../public/CMakeLists.txt')
    cmake_src, cmake_src_dict = parse_cmake(os.path.abspath(cmake_dir))
    cmake_hdr, cmake_yaml, cmake_hdr_dict, cmake_yaml_dict = parse_public_cmake(os.path.abspath(public_cmake_dir))

    gn_dir = os.path.join(current_dir, '../../../tools/es2panda/BUILD.gn')
    gn_src, gn_src_dict, gn_hdr, gn_hdr_dict, gn_yaml, gn_yaml_dict = parse_gn(os.path.abspath(gn_dir))
    
    src_consistent = compare_file_lists(cmake_src, cmake_src_dict, gn_src, gn_src_dict, "source file(.cpp)")
    hdr_consistent = compare_file_lists(cmake_hdr, cmake_hdr_dict, gn_hdr, gn_hdr_dict, "header file(.h)")
    yaml_consistent = compare_file_lists(cmake_yaml, cmake_yaml_dict, gn_yaml, gn_yaml_dict, "YAML file(.yaml)")
    
    if src_consistent and hdr_consistent and yaml_consistent:
        print("all file types are consistent beetween CMake and GN")
        return 0
    else:
        print("Warning! inconsistent file found beetween CMake and GN")
        return 1

if __name__ == "__main__":
    exit(main())