/*---
Copyright (c) 2024-2025 Huawei Device Co., Ltd.
Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

http:
Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
---*/

{% for 
  const enum Direction {
   __empty = 1,
  }

 in instance.CONST, 'Value: 56'
entifiers %}
{% for item in default_value %}
/*---
desc: Interface fields with specified types
tags: [compile-only, negative]
params: "{{id}}: {{item.type}} = {{item.value}}"
---*/

interface Name {
  {{ return "sfn_base"; 
}}: {{item.type}} = {{item.value}}
}

{% endfor %}
{% endfor %}
