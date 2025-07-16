#!/usr/bin/env python3
# coding=utf-8
#
# Copyright (c) 2025 Huawei Device Co., Ltd.
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
# http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

import subprocess
from pathlib import Path
from datetime import datetime


class Runner:
    def __init__(self, build_dir_path: Path, stdlib_path: Path, is_full_log: bool, is_qemu_run: bool) -> None:
        self.build_dir_path = build_dir_path
        self.stdlib_path = stdlib_path
        self.es2panda_bin = build_dir_path.joinpath('bin').joinpath('es2panda')
        self.is_full_log = is_full_log
        self.is_qemu_run = is_qemu_run

    def run_es2panda(self, args: list[str]) -> subprocess.CompletedProcess:
        command = [str(self.es2panda_bin)]
        if self.is_qemu_run:
            command.insert(0, 'qemu-aarch64')
        command.extend(args)
        result = subprocess.run(command, capture_output=True, text=True)
        return result

    def find_compiled_abc_files(self, ets_files: list[Path]) -> tuple[list[Path], list[Path]]:
        not_found_files = []
        found_files = []
        for ets_file in ets_files:
            file = (
                ets_file.parent
                .joinpath('compiled_abc_files')
                .joinpath(ets_file.name).with_suffix('.abc')
            )
            if not file.is_file():
                not_found_files.append(file)
            else:
                found_files.append(file)
        return not_found_files, found_files

    def process_es2panda(self, ets_files: list[Path], arktsconfig_file: Path) -> tuple:
        start_time = datetime.now()
        process_result = self.run_es2panda([
            '--arktsconfig', str(arktsconfig_file),
            '--stdlib', str(self.stdlib_path)
        ])
        finish_time = datetime.now()
        duration = (finish_time - start_time).total_seconds()
        not_found_files, found_files = self.find_compiled_abc_files(ets_files)
        return duration, process_result, not_found_files, found_files

    def log_success(
            self,
            suite_name: str,
            duration: float,
            file_count: int,
            command_args: list[str]
        ) -> None:
        print(f"  ✅  es2panda compilation for: {suite_name} IS SUCCESSFUL")
        print(f"\t⏱️  Execute time: {duration} sec.")
        print(f"\t⚒️  Compiled files number: {file_count}")
        print(f"\t💻  Command: \n\t  {' '.join(command_args)}")

    def log_failure(
            self,
            suite_name: str,
            command_args: list[str],
            not_found_files: list[Path]
        ) -> None:
        print(f"  ❌  es2panda compilation for: {suite_name} FAILED")
        print(f"\t💻  Command: \n\t  {' '.join(command_args)}")
        print('\t⚠️  Not found files:')
        for file in not_found_files:
            print(f"\t  🔴  {file}")

    def log_compilation_result(
            self,
            suite_name: str,
            duration: float,
            process_result: subprocess.CompletedProcess,
            found_files: list[Path],
            not_found_files: list[Path]
        ) -> None:
        if process_result.returncode == 0 and not not_found_files:
            self.log_success(suite_name, duration, len(found_files), process_result.args)
        else:
            self.log_failure(suite_name, process_result.args, not_found_files)

    def run_es2panda_test(
            self,
            suite_name: str,
            ets_files: list[Path],
            arktsconfig_file: Path
        ) -> subprocess.CompletedProcess:
        duration, process_result, not_found_files, found_files = self.process_es2panda(ets_files, arktsconfig_file)
        if self.is_full_log:
            self.log_compilation_result(suite_name, duration, process_result, found_files, not_found_files)
        return process_result
