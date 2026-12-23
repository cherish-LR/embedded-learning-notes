# C 语言过流计时器

这是我写的计时函数的 **PC 软件模拟练习**。测试使用合成的电流和时间戳，未连接 BMS 样机或电池。1,000 mA 和 100 ms 仅为练习参数。

函数直接接收毫安数值，首次超限时记录起点，持续超限达到 100 ms 时返回 `true`。电流回到 1,000 mA 或以下，或收到无效采样时，本轮计时结束。[作品集的参考示例](https://github.com/cherish-LR/bms-engineering-portfolio/tree/main/examples/overcurrent-timer)接收布尔型超限标志，延时由调用方配置。

## 编译与运行

克隆仓库后进入 `exercises/2026-12-22-overcurrent-timer/`。本目录包含计时实现 `overcurrent.c`、共享头文件 `overcurrent.h` 和提供 `main()` 的 `test_overcurrent.c`，无需其他练习文件。

Windows 下在支持 C11 的 Visual Studio Developer PowerShell 中运行。

```powershell
cl.exe /nologo /std:c11 /W4 /WX /TC /Fe:overcurrent-test.exe overcurrent.c test_overcurrent.c
if ($LASTEXITCODE -ne 0) { throw 'Build failed.' }
.\overcurrent-test.exe
```

Linux 或 macOS 下可使用 GCC 或 Clang 提供的 `cc`。

```sh
cc -std=c11 -Wall -Wextra -Wpedantic overcurrent.c test_overcurrent.c -o overcurrent-test && ./overcurrent-test
```

## 实际测试结果

已用 Windows MSVC 编译并运行，四组测试共 14 个模拟采样点全部通过。

| 场景 | 采样点 | 结果 |
| --- | ---: | --- |
| 持续超限 99 ms | 2 | 保持 `false` |
| 持续超限正好 100 ms | 2 | 到时返回 `true` |
| 电流回落后重新计时 | 5 | 从 70 ms 重新计时，169 ms 未触发，170 ms 触发 |
| 无效采样后重新计时 | 5 | 300 ms 的无效采样未触发，320 ms 重新计时，419 ms 未触发，420 ms 触发 |

成功时最后一行显示 `PASS all 4 cases (14 samples)`。任一用例失败时，程序会报告采样时刻和预期输出，并返回非零退出码。

[查看当天的 C 语言复习记录](../../notes/2026-12-22-c-overcurrent-timer-review.md)
