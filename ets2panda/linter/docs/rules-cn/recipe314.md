## 带引号的连字符属性已弃用

**规则：** `sdk-no-literal-as-property-name`

在ArkTS1.2中，对象的属性名称必须是有效标识符，不支持使用单引号和连字符。当属性值为字符串或数字时，应将其名称修改为小驼峰格式。

**ArkTS1.1**
```typescript
// ArkTS1.1API定义
export interface RequestHeaders {
    'authorization'?: string;
    'content-type': string,
    'x-custom-header': string
};
// ArkTS1.1应用代码
const headers: RequestHeaders = {
    'content-type': 'application/json',
    'x-custom-header': 'custom-value',
    'authorization': 'Bearer your-token-here'
};
```

**ArkTS1.2**
```typescript
// ArkTS1.2API定义
export interface RequestHeaders {
    authorization?: string;
    contentType: string;
    xCustomHeader: string;
};

// ArkTS1.2应用代码
const headers: RequestHeaders = {
    contentType: 'application/json',  // 必填
    xCustomHeader: 'my-custom-value' // 必填
};
```