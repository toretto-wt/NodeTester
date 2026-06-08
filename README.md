# Node.js N-API 调用 C++ Demo

这个示例通过 Node.js 提供的 ABI 稳定接口 N-API，将一个独立的 C++ `Calculator`
类暴露给 JavaScript。

## 目录结构

```text
.
├── binding.gyp             # node-gyp 构建配置
├── native/
│   ├── calculator.h        # C++ 库接口
│   ├── calculator.cpp      # C++ 库实现
│   └── addon.cpp           # N-API 绑定层
├── index.js                # JavaScript 模块入口
├── demo.js                 # 使用示例
└── test/addon.test.js      # 测试
```

## 构建与运行

需要 Node.js、npm、Python 以及本机 C++ 编译工具链。

```bash
npm install
npm run build
npm run demo
npm test
```

预期输出：

```text
20 + 22 = 42
Hello, Node.js from C++!
```

`native/calculator.*` 不依赖 Node.js；`native/addon.cpp` 负责 JavaScript 参数校验、
类型转换和导出函数。实际项目中可以用同样方式将现有 C++ 库接入绑定层。
