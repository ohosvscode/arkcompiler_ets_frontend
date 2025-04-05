/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

// Define function argument class
export class ApiFuncArg {
  name: string;
  type: string;

  constructor(data: Partial<ApiFuncArg>) {
    this.name = data.name || "";
    this.type = data.type || "";
  }
}

// Define the parent API class (recursive structure)
export class ParentApi {
  api_name: string;
  api_type: string;
  api_property_type: string;
  parent_api: ParentApi | null;

  constructor(data: Partial<ParentApi> = {}) {
    this.api_name = data.api_name || "";
    this.api_type = data.api_type || "";
    this.api_property_type = data.api_property_type || "";

    // If parent_api is {} or undefined, set it to null.
    this.parent_api = data.parent_api && Object.keys(data.parent_api).length > 0
      ? new ParentApi(data.parent_api)
      : null;
  }
}

// Define the API information class
export class ApiInfo {
  api_name: string;
  api_type: string;
  api_optional: boolean;
  api_auto_fix: boolean;
  api_auto_fix_context: string;
  api_func_args: ApiFuncArg[];
  api_property_type: string;
  api_change_type: string;
  parent_api: ParentApi;

  constructor(data: Partial<ApiInfo>) {
    this.api_name = data.api_name || "";
    this.api_type = data.api_type || "";
    this.api_optional = data.api_optional || false;
    this.api_auto_fix = data.api_auto_fix || false;
    this.api_auto_fix_context = data.api_auto_fix_context || "";
    this.api_func_args = (data.api_func_args || []).map(arg => new ApiFuncArg(arg));
    this.api_property_type = data.api_property_type || "";
    this.api_change_type = data.api_change_type || "";

    // init parent_api
    this.parent_api = new ParentApi(data.parent_api || {});
  }
}

// Define the API list item class
export class ApiListItem {
  import_path: string[];
  file_path: string[];
  api_info: ApiInfo;

  constructor(data: Partial<ApiListItem>) {
    this.import_path = data.import_path || [];
    this.file_path = data.file_path || [];
    this.api_info = new ApiInfo(data.api_info || {});
  }
}

// Define the top-level API list class
export class ApiList {
  api_list: ApiListItem[];

  constructor(data: Partial<ApiList>) {
    this.api_list = (data.api_list || []).map(item => new ApiListItem(item));
  }
}