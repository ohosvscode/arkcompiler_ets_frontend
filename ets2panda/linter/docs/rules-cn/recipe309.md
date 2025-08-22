## 可选方法已弃用

**规则：** `sdk-optional-methods`

请使用可选属性替代可选方法。

**ArkTS1.1**
```typescript
// ArkTS1.1API定义
interface NativeMediaPlayerBridge {
  resumePlayer?(): void
}

// ArkTS1.1应用代码
import NativeMediaPlayerBridge from 'xxx'
class MediaPlayer implements NativeMediaPlayerBridge {
  resumePlayer(): void { // 错误
  }
}
const player1 = new MediaPlayer();
```

**ArkTS1.2**
```typescript
// ArkTS1.2API定义
type ResumePlayerFn = () => void;
interface NativeMediaPlayerBridge {
  resumePlayer?: ResumePlayerFn;
}

// ArkTS1.2应用代码
class MediaPlayer implements NativeMediaPlayerBridge {
    resumePlayer?: ResumePlayerFn;
    // 或者resumePlayer: ResumePlayerFn | undefined;
    constructor(resumePlayer?: ResumePlayerFn) {
         this.resumePlayer = resumePlayer;
    }
}
let defaultResumePlayer: ResumePlayerFn = () => {}
const player1 = new MediaPlayer(defaultResumePlayer);
```