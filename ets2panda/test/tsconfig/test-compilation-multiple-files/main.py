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

import argparse
import shutil
import sys
from typing import Dict
from pathlib import Path
from parse_options import Parser
from file_creator import FileCreator
from test_runner import Runner
from subprocess import CompletedProcess


def run_es2panda(
        runner: Runner,
        suite_name: str,
        files_number: int,
        template_path: Path,
        generated_ets_files_root: Path
    ) -> CompletedProcess:
    suite_output_dir = generated_ets_files_root.joinpath(suite_name)
    ets_files = FileCreator().create_ets_files(files_number, template_path, suite_output_dir)
    arktsconfig_file = FileCreator().create_arktsconfig_file(suite_output_dir, ets_files)
    return runner.run_es2panda_test(suite_name, ets_files, arktsconfig_file)


def get_result_es2panda_running(
        runner: Runner,
        template_path: Path,
        files_number: int,
        generated_ets_files_root: Path
    ) -> Dict[str, CompletedProcess]:
    result: Dict[str, CompletedProcess] = {}
    for template in template_path:
        name = Path(template.stem).stem
        es2panda_result = run_es2panda(
            runner,
            name,
            files_number,
            template.resolve(),
            generated_ets_files_root,
        )
        result[name] = es2panda_result
    return result


def load_kfl(kfl: Path) -> list[str]:
    lines = []
    with open(kfl, 'r') as file:
        for line in file:
            lines.append(line.strip())
    return lines


def get_new_failures(
        result: Dict[str, CompletedProcess],
        files_number: int,
        kfl_file: Path
    ) -> Dict[str, CompletedProcess]:
    print('\n📈 Result:')
    print(f"\n  ℹ️ Number of files to compile: {files_number}\n")
    kfl = load_kfl(kfl_file)
    new_failures: Dict[str, CompletedProcess] = {}
    for suite, process_result in result.items():
        if process_result.returncode == 0:
            print(f"  🟢 Suite: {suite}")
            print(f"     Exit code: {process_result.returncode}\n")
        else:
            print(f"  🔴 Suite: {suite}")
            print(f"     Exit code: {process_result.returncode}\n")
            if suite not in kfl:
                new_failures[suite] = process_result
    return new_failures


def process_new_failures(new_failures: Dict[str, CompletedProcess], log_files_root: Path) -> None:
    if len(new_failures):
        print(f"💀 New failures:")
        log_files_root.mkdir(parents=True, exist_ok=True)
        for suite, process_result in new_failures.items():
            print(f"  🔴 Suite: {suite}")
            if process_result.stdout:
                FileCreator().write_to_file(log_files_root.joinpath(f"{suite}-stdout.txt"), process_result.stdout)
            if process_result.stderr:
                FileCreator().write_to_file(log_files_root.joinpath(f"{suite}-stderr.txt"), process_result.stderr)
        sys.exit(1)
    else:
        sys.exit(0)


def main() -> None:
    args = Parser(argparse.ArgumentParser()).get_parse_args()

    current_dir = Path(__file__).resolve().parent
    generated_ets_files_root = current_dir.joinpath('generated_ets_files')
    templates_root = current_dir.joinpath('templates')
    log_files_root = current_dir.joinpath('logs')
    kfl_file = current_dir.joinpath('known_failures.kfl')

    files_number: int = args.files_number
    template_path: Path = args.template_path
    is_clean_generated_artifacts: bool = args.is_clean_generated_artifacts
    build_dir_path: Path = args.build_dir_path
    stdlib_path: Path = args.stdlib_path
    is_full_log: bool = args.is_full_log
    is_qemu_run: bool = args.is_qemu_run

    runner = Runner(build_dir_path, stdlib_path, is_full_log, is_qemu_run)

    result: Dict[str, CompletedProcess] = {}

    if template_path:
        result = get_result_es2panda_running(runner, template_path, files_number, generated_ets_files_root)
    else:
        result = get_result_es2panda_running(runner, templates_root.iterdir(), files_number, generated_ets_files_root)

    if is_clean_generated_artifacts:
        shutil.rmtree(generated_ets_files_root)

    new_failures = get_new_failures(result, files_number, kfl_file)
    process_new_failures(new_failures, log_files_root)


if __name__ == "__main__":
    main()
