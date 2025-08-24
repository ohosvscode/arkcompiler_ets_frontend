## void类型已弃用

**规则：** `sdk-limited-void-type`

ArkTS1.2中void类型已弃用，请用undefined代替。
 
**ArkTS1.1**
```typescript
// ArkTS1.1API定义
type AsyncOrVoidMethod = () => Promise<void> | void;

// ArkTS1.1应用代码
const syncFunction: AsyncOrVoidMethod = () => {
  console.log("This is a sync function");
  // 隐式返回void
};
```

**ArkTS1.2**
```typescript
// ArkTS1.2API定义
type AsyncOrVoidMethod = () => Promise<void> | undefined;

// ArkTS1.2应用代码
const syncFunction: AsyncOrVoidMethod = () => {
  console.log("This is a sync function");
  return undefined;
};
```