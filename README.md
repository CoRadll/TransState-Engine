# 交易状态机引擎 TransState Engine
 
> 简介：基于业务状态机和动作注入的具备基础接口的交易系统引擎

## 介绍

一个 C++17 实现的表驱动业务状态机引擎。

状态转移规则集中在 `orderMatrix.hpp` 的二维数组中，行是状态、列是事件、值是目标状态。引擎本身只做三件事：查表、执行注入的动作、持久化。新增状态或事件只需要改矩阵，引擎代码不动。

存储通过 `IStorage` 接口抽象，目前有内存和文件两种实现，切换只需改 `configs/system.conf`。

---
## 📁 项目结构 (Directory Structure)
.
├── include/          # 头文件 (.h)
├── src/              # 源文件 (.cpp)
├── configs/          # 配置文件 (.conf)
├── data/             # 数据存放位置 (.dat)
├── README.md         # 项目说明
└── .gitignore        # Git忽略规则

---
## 编译运行

```cmd
build.bat
order_system.exe
```

命令行输入 `create 1001`、`pay 1001`、`list` 等命令操作订单，`exit` 退出。

---

## 在代码中调用

引擎的入口只有一个函数，在 `orderSys/domain/init.hpp`：

```cpp
#include "orderSys/domain/init.hpp"

auto domain = orderSys::domain::createOrderSystem();
```

它返回一个 `core::OrderDomain` 对象，之后所有操作都通过它，方法都在 `core/orderDomain.hpp`：

```cpp
auto r = domain.doPay(1001);
if (r.success) {
    std::cout << r.message << std::endl;
}
```

返回值是 `common/actionReturn.hpp` 里的 `ActionReturn`，只有两个字段：

```cpp
struct ActionReturn {
    bool success;
    std::string message;
};
```

**整个引擎不依赖任何 UI 框架**，只用标准库。要接到 Qt、命令行、Web 后端，都只需要认识上面这三个头文件。

### 后续处理

调用引擎方法后执行自定义逻辑，主要方式是调用方包装：

```cpp
auto r = domain.doPay(1001);
if (r.success) refreshUI(1001);
```

引擎另提供 `setAction` 动作注入。注入的回调是无状态的（不携带订单 ID 和状态上下文），适合全局打点，如计数器、全局通知。需要按订单处理有状态的后续逻辑时，建议用调用方包装。setAction注入示例见 `exampleActions.cpp`。

### 集成到其他程序时注意

- **工作目录**：`createOrderSystem()` 相对路径读 `configs/system.conf`，程序的工作目录必须是项目根目录。Qt Creator 默认在 build 目录运行，需要在 `.pro` / `CMakeLists.txt` 里设 `QMAKE_POST_LINK` 或用 `QDir::setCurrent` 切换。
- **字符串转换**：`ActionReturn.message` 是 `std::string`，Qt 里用 `QString::fromStdString()` 转一次即可，不要把 `QString` 传进引擎。
- **构建**：不用 `build.bat` 时，把所有 `src/orderSys/common/*.cpp`、`core/*.cpp`、`domain/*.cpp` 加进构建系统，include 路径指向 `include/`。

---

## 设计边界

- **单例语义**：`createOrderSystem()` 内部使用 static 引擎，进程内只存在一个引擎实例，配置在首次调用时生效。

- **并发**：引擎不内置锁。引擎不假设调用方的并发策略，也不为单线程场景强加锁开销。

- **数据暴露**：`IStorage::getData()` 返回内部容器的 `const` 引用，以换取零拷贝读取。代价是接口绑定于 `std::map`，且调用方需保证遍历期间不发生并发写。

---

## 配置

`configs/system.conf`：

```ini
storage = file        # 或 memory
data_file = data/orders.dat
log_level = info      # info / error / none
log_file = logger.txt
```

---

## 状态流转

```
Pending --Pay--> Paid --Ship--> Shipped --Confirm--> Completed
   |               |
   +--Cancel-->Cancelled<--Refund--+
```

---

## 一点说明

这是个引擎，不是订单系统。内核部分（`OrderSM`）不关心“订单”是什么，只关心“当前状态 + 事件 → 目标状态”这件事。把它换成工单、审批流、游戏角色状态机，只要换掉矩阵和业务层的翻译，引擎本身不用改。
```
