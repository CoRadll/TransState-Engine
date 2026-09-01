#include <iostream>
#include <array>
#include <functional>
#include <map>
#include <memory>
#include <fstream>
#include <string>

struct StateAction
{
	void onPaid(){};
	void onShipped(){};
	void onCompleted(){};
	void onCancelled(){};
};

struct EventAction
{
	void pay(){};
	void ship(){};
	void confirm(){};
	void cancel(){};
	void refund(){};
};

namespace orderSys
{
	StateAction stateAction;
	EventAction eventAction;
	
	enum class orderState
	{
		Pending,
		Paid,
		Shipped,
		Completed,
		Cancelled,
		Invalid
	};
	
	enum class orderEvent
	{
		Pay,
		Ship,
		Confirm,
		Cancel,
		Refund
	};
	
	std::array<std::array<orderState, 5>, 6> orderMatrix = 
	{{
		{orderState::Paid, orderState::Invalid, orderState::Invalid, orderState::Cancelled, orderState::Invalid},
		{orderState::Invalid, orderState::Shipped, orderState::Invalid, orderState::Cancelled, orderState::Cancelled},
		{orderState::Invalid, orderState::Invalid, orderState::Completed, orderState::Invalid, orderState::Invalid},
		{orderState::Invalid, orderState::Invalid, orderState::Invalid, orderState::Invalid, orderState::Invalid},
		{orderState::Invalid, orderState::Invalid, orderState::Invalid, orderState::Invalid, orderState::Invalid},
		{orderState::Invalid, orderState::Invalid, orderState::Invalid, orderState::Invalid, orderState::Invalid}
	}};
	
	std::map<orderState, std::function<void()>> stateActions = 
	{		
		{orderState::Paid, [](){stateAction.onPaid();}},
		{orderState::Shipped, [](){stateAction.onShipped();}},
		{orderState::Cancelled, [](){stateAction.onCancelled();}},
		{orderState::Completed, [](){stateAction.onCompleted();}}
	};
	
	class IStorage
	{
	public:
		virtual ~IStorage() = default;
		virtual orderState load(uint32_t orderID) const = 0;
		virtual void save(uint32_t orderID, orderState state) = 0;
		virtual bool create(uint32_t orderID, orderState state = orderState::Pending) = 0;
	};
	
	class memoryStorage : public IStorage
	{
	private:
		
		std::map<uint32_t, orderState> data;
		
	public:
		
		orderState load(uint32_t orderID) const override
		{
			auto itState = this->data.find(orderID);
			if(itState == this->data.end())
				return orderState::Invalid;
			else
				return itState->second;
		}
		
		void save(uint32_t orderID, orderState state) override
		{
			auto itState = this->data.find(orderID);
			if(itState != this->data.end())
				itState->second = state;
		}
		
		bool create(uint32_t orderID, orderState state = orderState::Pending) override
		{
			auto [it, inserted] = data.insert({orderID, state});
			return inserted;
		}
	};
	
	class fileStorage : public IStorage
	{
	private:
		std::map<uint32_t, orderState> data;
		std::string filePath;
		void writeData(std::ofstream& out, uint32_t id, orderState state)
		{
			uint8_t rawState = static_cast<uint8_t>(state);
			out.write(reinterpret_cast<const char*>(&id), sizeof(id));
			out.write(reinterpret_cast<const char*>(&rawState), sizeof(rawState));
		};
		
		bool readData(std::ifstream& in, uint32_t& id, orderState& state)
		{
			uint8_t rawState;
			if(!in.read(reinterpret_cast<char*>(&id), sizeof(id)))
			   return false;
			
			if(!in.read(reinterpret_cast<char*>(&rawState),sizeof(rawState)))
				return false;
			
			state = static_cast<orderState>(rawState);
			return (static_cast<int>(state) >=0 && static_cast<int>(state) <= 4);
		};
		
		void flush()
		{
			std::ofstream out(filePath, std::ios::binary);
			if(!out.is_open())
				throw std::runtime_error("flush error: "+ filePath);
			
			for(const auto& [id, state]: data)
				writeData(out, id, state);
				
			out.close();
		};
		
		void loadFile()
		{
			std::ifstream in(filePath, std::ios::binary);
			if(!in.is_open())
				return;
			
			uint32_t id;
			orderState state;
			while(readData(in, id, state))
				data[id] = state;
			
			in.close();
		};
		
	public:
		explicit fileStorage(const std::string& path)
		:filePath(path)
		{
			loadFile();
		}
		
		orderState load(uint32_t orderID) const override
		{
			auto itState = this->data.find(orderID);
			if(itState == this->data.end())
				return orderState::Invalid;
			else
				return itState->second;
		}
		
		void save(uint32_t orderID, orderState state) override
		{
			auto itState = this->data.find(orderID);
			if(itState != this->data.end())
			{
				itState->second = state;
				flush();
			}
		}
		
		bool create(uint32_t orderID, orderState state = orderState::Pending) override
		{
			auto [it, inserted] = data.insert({orderID, state});
			if(inserted)
				flush();
			return inserted;
		}
	};
	
	class orderSM
	{
	private:
		
		const std::array<std::array<orderState, 5>, 6>& matrixRef = orderMatrix; 
		std::map<orderState, std::function<void()>> stateActions;
		std::map<orderEvent, std::function<void()>> eventActions;
		std::shared_ptr<IStorage> storage = nullptr;
		
	public:
		
		explicit orderSM(std::shared_ptr<IStorage> storage)
		{
			this->storage = storage;
		};
		
		void setAction(std::map<orderState, std::function<void()>> actions)
		{
			this->stateActions = actions;
		};
		void setAction(std::map<orderEvent, std::function<void()>> actions)
		{
			this->eventActions = actions;
		};

		orderState getState(uint32_t orderID) const
		{
			return storage->load(orderID);
		};
		
		bool processorAction(uint32_t orderID, orderEvent event)
		{	
			orderState state = getState(orderID);
			if(state == orderState::Invalid)
				return false;
			
			size_t row = static_cast<size_t>(state);
			size_t col = static_cast<size_t>(event);
			orderState nextState = matrixRef[row][col];
			
			if(nextState == orderState::Invalid)
				return false;
			else
			{
				auto itEvent = eventActions.find(event);
				if(itEvent != eventActions.end())
					itEvent->second();
				
				auto itState = stateActions.find(nextState);
				if(itState != stateActions.end())
					itState->second();
				
				storage->save(orderID, nextState);
				return true;
			}
		}
	};
}
int main() {
	using namespace orderSys;
	
	std::cout << "=== 批量执行 Ship 事件并显示结果 ===\n";
	
	// 1. 创建文件存储，加载 orders.dat
	std::shared_ptr<IStorage> storage;
	try {
		storage = std::make_shared<fileStorage>("orders.dat");
	} catch (const std::exception& e) {
		std::cerr << "加载文件失败: " << e.what() << "\n";
		std::cerr << "请先运行生成数据的程序创建 orders.dat\n";
		return 1;
	}
	
	// 2. 创建状态机引擎并注入状态动作（用于观察动作触发）
	orderSM sm(storage);
	std::map<orderState, std::function<void()>> stateActions = {
	{orderState::Paid,      [](){ std::cout << "  [Action] Entering Paid\n"; }},
		{orderState::Shipped,   [](){ std::cout << "  [Action] Entering Shipped\n"; }},
		{orderState::Completed, [](){ std::cout << "  [Action] Entering Completed\n"; }},
		{orderState::Cancelled, [](){ std::cout << "  [Action] Entering Cancelled\n"; }}
	};
	sm.setAction(stateActions);
	
	// 3. 已知的订单 ID（与生成数据时一致）
	std::vector<uint32_t> orderIds = {1001, 1002, 1003, 1004, 1005};
	
	// 4. 先显示初始状态（加载后的状态）
	std::cout << "\n初始状态：\n";
	for (uint32_t id : orderIds) {
		orderState st = sm.getState(id);
		std::cout << "  Order " << id << " : " << static_cast<int>(st);
		switch (st) {
			case orderState::Pending:   std::cout << " (Pending)"; break;
			case orderState::Paid:      std::cout << " (Paid)"; break;
			case orderState::Shipped:   std::cout << " (Shipped)"; break;
			case orderState::Completed: std::cout << " (Completed)"; break;
			case orderState::Cancelled: std::cout << " (Cancelled)"; break;
			default:                    std::cout << " (Invalid)"; break;
		}
		std::cout << "\n";
	}
	
	// 5. 对所有订单执行 Ship 事件
	std::cout << "\n>>> 对所有订单执行 Ship 事件...\n";
	for (uint32_t id : orderIds) {
		std::cout << "  Order " << id << " : ";
		bool ok = sm.processorAction(id, orderEvent::Ship);
		std::cout << (ok ? "成功" : "失败 (状态不合法或订单不存在)") << "\n";
	}
	
	// 6. 显示执行后的状态
	std::cout << "\n执行 Ship 后的状态：\n";
	for (uint32_t id : orderIds) {
		orderState st = sm.getState(id);
		std::cout << "  Order " << id << " : " << static_cast<int>(st);
		switch (st) {
			case orderState::Pending:   std::cout << " (Pending)"; break;
			case orderState::Paid:      std::cout << " (Paid)"; break;
			case orderState::Shipped:   std::cout << " (Shipped)"; break;
			case orderState::Completed: std::cout << " (Completed)"; break;
			case orderState::Cancelled: std::cout << " (Cancelled)"; break;
			default:                    std::cout << " (Invalid)"; break;
		}
		std::cout << "\n";
	}
	
	std::cout << "\n=== 操作完成 ===\n";
	return 0;
}









