# C 语言过流计时器

这是我写的计时函数的 **PC 软件模拟练习**。测试输入是构造的电流和时间戳，未接入 BMS 样机、电池或测量仪器。1,000 mA 和 100 ms 仅为练习参数。

个人实现直接接收以毫安为单位的电流，在函数里判断是否超限。首次超限记录起点，持续超限达到 100 ms 才返回 `true`。电流回落到 1,000 mA 或以下，或收到无效采样时，结束本轮计时。[作品集的参考示例](https://github.com/cherish-LR/bms-engineering-portfolio/tree/main/examples/overcurrent-timer)接收布尔型超限标志，延时由调用方配置。

归档版把原练习依赖的类型与常量声明放在 `overcurrent.c` 中，计时函数的逻辑保持原样。教学脚手架和测试源码保留在本地。

## 编译与运行

### 单独编译 `overcurrent.c`

源码只引用 C 标准头文件 `<stdbool.h>` 和 `<stdint.h>`，无需项目自定义头文件。在 Visual Studio 的 Developer PowerShell 中进入本目录，然后运行。

```powershell
cl.exe /nologo /std:c11 /W4 /WX /TC /c overcurrent.c
```

这会生成 `overcurrent.obj`。计时函数没有 `main()`，因此单独链接这个文件无法生成可执行程序。

### 用原测试驱动运行 PC 软件模拟

本地的 `test_overcurrent.c` 提供 `main()`，并使用同目录下的 `overcurrent.h`。这两个文件属于原测试配套，保留在本地。将下面的路径替换为原练习目录，仍从本仓库的练习目录运行命令。

```powershell
$practice = 'C:\path\to\local-practice'
$driver = Join-Path $practice 'test_overcurrent.c'
cl.exe /nologo /std:c11 /W4 /WX /TC "/I$practice" /Fe:overcurrent-test.exe overcurrent.c $driver
if ($LASTEXITCODE -ne 0) { throw 'Build failed.' }
.\overcurrent-test.exe
```

运行成功后会看到 `All 3 cases passed.`。仅检出公开仓库时，可以执行上一节的模块编译。

## 实际测试结果

本次使用 MSVC 单独编译了归档源码，再与原测试驱动一起编译并运行。三组共 11 个模拟采样点全部通过。

| 场景 | 采样点 | 结果 |
| --- | ---: | --- |
| 持续超限 99 ms | 2 | 保持 `false`，通过 |
| 持续超限正好 100 ms | 2 | 到时返回 `true`，通过 |
| 电流回到阈值后再次超限 | 7 | 从 70 ms 重新计时，169 ms 返回 `false`，170 ms 返回 `true`，通过 |

测试驱动给这三组场景传入的都是有效采样，读取失败分支尚未单独测试。

[查看当天的 C 语言复习记录](../../notes/2026-12-22-c-overcurrent-timer-review.md)
