# 测试与静态验收

阶段一不进行真机验证，只执行静态检查与主机单元测试。

## 主机单元测试

```bash
./scripts/run-host-tests.sh
```

测试项：

| 测试文件 | 覆盖范围 |
|---|---|
| `test_protocol.c` | 控制包映射、状态包往返、异常长度与空指针 |
| `test_pid.c` | PID 输出限幅、积分限幅 |
| `test_mixer.c` | 中位输出、满横滚混控、参数错误 |

## 静态编译

```bash
./scripts/build-firmware.sh build
```

该命令只执行 `idf.py set-target` 与 `idf.py build`，不执行 `flash` 或 `monitor`。

## 文档构建

```bash
./scripts/build-docs.sh
```

## 验收清单

- [ ] 主机单元测试全部通过；
- [ ] ESP-IDF 工程可配置、可编译；
- [ ] 中文文档章节齐全；
- [ ] 新增 C 文件均有中文文件级注释；
- [ ] 公共 API 均有中文 Doxygen 注释；
- [ ] 协议字段与单元测试一致；
- [ ] 未验证硬件参数已列入接手指南；
- [ ] 旧 Python 示例在验收后删除。
