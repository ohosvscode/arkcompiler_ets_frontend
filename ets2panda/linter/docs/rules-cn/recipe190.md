## 函数类型转换及兼容原则

**规则：** `arkts-incompatible-function-types`

**规则解释：**

当函数类型返回void时，ArkTS1.1可返回任意类型，而ArkTS1.2只能返回void类型。

**变更原因：**
 
对于函数类型转换，ArkTS1.1和ArkTS1.2都遵循参数逆变和返回类型协变的规则。有关逆变和协变的详细解释，请参见[逆变和协变](#逆变和协变)。

当函数类型返回void时，由于ArkTS1.1与ArkTS1.2中void类型的变化，ArkTS1.2仅支持返回void类型。请参考[void类型只能用在返回类型的场景](#void类型只能用在返回类型的场景)。

**适配建议：**

1. 修改返回类型为void。

2. 在外包裹一层void箭头函数。

**示例：**

**ArkTS1.1**

```typescript
type F = () => void;
// 可返回任意类型
let f: F = (): number => {
  return 0;
}
```

**ArkTS1.2**

```typescript
type F = () => void;
// 改为相同的返回类型
let f1: F = (): void => {};
// 在外包裹一层void箭头函数
let f2: F = () => {
  ((): number => {
    return 0;
  })()
}
```