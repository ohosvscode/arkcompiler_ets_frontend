## API路径已更改

**规则：** `sdk-no-decl-with-duplicate-name`

在ArkTS1.2中，所有对象不再作为全局对象，而是置于各自的模块中。开发者需通过import语句引入后使用。

**ArkTS1.1**
```typescript
// ArkTS1.1
declare interface LinearGradient {}
declare class LinearGradient {}

// ArkTS1.1应用代码
const lg: LinearGradient = {};
const lg2: LinearGradient = new LinearGradient();
```

**ArkTS1.2**
```typescript
// ArkTS1.2，分别放在两个模块中
// @ohos.arkui.a.d.ts
declare interface LinearGradient {}
export { LinearGradient }
// @ohos.arkui.b.d.ts
declare class LinearGradient {}
export { LinearGradient }

// ArkTS1.2应用代码
import { LinearGradient } from '@ohos.arkui.a.d.ts';
import { LinearGradient as LinearGradientClass } from '@ohos.arkui.b.d.ts';
const lg: LinearGradient = {};
const lg2: LinearGradientClass = new LinearGradientClass();
```