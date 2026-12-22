# C 语言过流计时器

这是我写的计时函数的 **PC 软件模拟练习**。测试输入是构造的电流和时间戳，未接入 BMS 样机、电池或测量仪器。1,000 mA 和 100 ms 仅为练习参数。

个人实现直接接收以毫安为单位的电流，在函数里判断是否超限。首次超限记录起点，持续超限达到 100 ms 才返回 `true`。电流回落到 1,000 mA 或以下，或收到无效采样时，结束本轮计时。[作品集的参考示例](https://github.com/cherish-LR/bms-engineering-portfolio/tree/main/examples/overcurrent-timer)接收布尔型超限标志，延时由调用方配置。

归档版把原练习依赖的类型与常量声明放在 `overcurrent.c` 中，计时函数的逻辑保持原样。教学脚手架和测试源码保留在本地。

## 编译与运行

在 Visual Studio 的 Developer PowerShell 中，进入本目录并编译归档的 C11 模块。

```powershell
cl.exe /nologo /std:c11 /W4 /WX /TC /c overcurrent.c
```

这条命令生成目标文件。要复跑原有测试，在保留本地练习文件的前提下，用同一个终端运行下面的命令。把 `C:\path\to\local-practice` 换成原练习目录。命令使用本目录的 `overcurrent.c` 和本地测试驱动生成可执行文件。

```powershell
$practice = 'C:\path\to\local-practice'
cl.exe /nologo /std:c11 /W4 /WX /TC "/I$practice" /Fe:overcurrent-test.exe overcurrent.c (Join-Path $practice 'test_overcurrent.c')
.\overcurrent-test.exe
```

## 实际测试结果

本次使用 MSVC 单独编译了归档源码，再与原测试驱动一起编译并运行。三组共 11 个模拟采样点全部通过。

| 场景 | 采样点 | 结果 |
| --- | ---: | --- |
| 持续超限 99 ms | 2 | 保持 `false`，通过 |
| 持续超限正好 100 ms | 2 | 到时返回 `true`，通过 |
| 电流回到阈值后再次超限 | 7 | 从 70 ms 重新计时，169 ms 返回 `false`，170 ms 返回 `true`，通过 |

测试驱动给这三组场景传入的都是有效采样，读取失败分支尚未单独测试。

[查看当天的 C 语言复习记录](../../notes/2026-12-22-c-overcurrent-timer-review.md)
