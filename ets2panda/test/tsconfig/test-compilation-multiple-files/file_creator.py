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

import jinja2
import json
import os
from pathlib import Path
from typing import Any, Callable, Union


class FileCreator:
    def get_opener(self, mode: int) -> Callable[[Union[str, Path], int], int]:
        def opener(path_name: Union[str, Path], flags: int) -> int:
            return os.open(path_name, os.O_RDWR | os.O_APPEND | os.O_CREAT | flags, mode)
        return opener

    def write_to_file(self, file_path: Path, contain: Any, mode: int = 0o644) -> None:
        with open(file_path, mode='w+', encoding='utf-8', opener=self.get_opener(mode)) as file:
            if file_path.suffix == '.json':
                json.dump(contain, file, ensure_ascii=False, indent=4)
            else:
                file.write(contain)

    def create_ets_files(self, num_files: int, template_path: Path, target_dir: Path) -> list[Path]:
        target_dir.mkdir(parents=True, exist_ok=True)

        with open(template_path, 'r', encoding='utf-8') as file:
            template_content = file.read()

        template = jinja2.Template(template_content)
        ets_files = list()
        for i in range(1, num_files + 1):
            rendered_content = template.render(file_number=i, files_number=num_files)
            file_name = f"file_{i}.ets"
            file_path = target_dir.joinpath(file_name)
            self.write_to_file(file_path, rendered_content)
            ets_files.append(file_path)
        return ets_files

    def create_arktsconfig_file(self, out_dir_root: Path, ets_files: list[Path]) -> Path:
        out_dir = out_dir_root.joinpath('compiled_abc_files')
        out_dir.mkdir(parents=True, exist_ok=True)
        filename = 'arktsconfig.json'
        file_path = out_dir_root.joinpath(filename)
        data = {
            "compilerOptions": {
                "outDir": str(out_dir)
            },
            "files": [str(path) for path in ets_files]
        }
        self.write_to_file(file_path, data)
        return file_path
