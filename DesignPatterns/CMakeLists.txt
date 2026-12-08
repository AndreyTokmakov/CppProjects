cmake_minimum_required(VERSION 3.16 FATAL_ERROR)

project(DesignPatterns)
set(CMAKE_CXX_STANDARD 26)
set(CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS_RELEASE} -pthread")
set(PROJECT_VERSION 1.0.0.0)
project(${PROJECT_NAME} VERSION ${PROJECT_VERSION} LANGUAGES CXX)

add_compile_options(-c -O3 -std=c++26
		-Wall
		-Wextra
		-Wnrvo  #  warns you if NRVO is possible but the compiler didn’t perform it.
)

# include all components
add_executable(${PROJECT_NAME}
		main.cpp
		AbstractFactory/AbstractFactory.cpp
		AbstractFactory/ShapeFactory.cpp
		Adapter/Adapter.cpp
		Adapter/USBAdapter.cpp
		Builder/Builder.cpp
		Builder/BlochBuilder.cpp

		Bridge/Bridge.cpp
		Bridge/DrawingBridge.cpp
		Bridge/DrawingBridgeTwo.cpp
		Bridge/Logger.cpp

		ChainOfResponsibility/ChainOfResponsibility.cpp
		ChainOfResponsibility/Handlers_1.cpp
		ChainOfResponsibility/Handlers_2.cpp
		ChainOfResponsibility/FrequencyValidator.cpp
		ChainOfResponsibility/FrequencyValidator_Pipeline.cpp
		ChainOfResponsibility/PacketProcessing_Pipeline.cpp
		ChainOfResponsibility/PacketProcessing_Pipeline2.cpp

		Command/Command.cpp
		Command/Command_MethodPtr.cpp
		Command/FilesystemCommandDispatcher.cpp
		Command/Command_CRTP.cpp
		Command/CommandBusHandler.cpp
		Command/CommandBusHandler_Crtp.cpp

		Composite/Composite.cpp
		CRTP/CRTP.cpp
		CRTP/CRTP.h
		CRTP/ObjectCounter.cpp
		CRTP/CRTP_InvokeMethods.cpp
		CRTP/Policy_Based_Design.cpp
		CRTP/Simple_Comparable_Base.cpp
		CRTP/CRTP_Cloneable.cpp
		Decorator/Decorator.cpp
		FabricMethod/FabricMethod.h
		FabricMethod/FabricMethod.cpp
		FabricMethod/FabricMethod2.cpp

		FactoryMethod_TypeSequence/FactoryMethod_TypeSequence.cpp

		Factory_Registry/Factory_Registry_Basic.cpp
		Factory_Registry/Factory_Registry_CompileTime.cpp

		Facade/Facade.cpp Facade/Facade.h
		Filter/Filter.cpp Filter/Filter.h Filter/Filter_ColorSize.cpp

		Flyweight/Flyweight.cpp
		Flyweight/IconFlyweight.cpp
		Flyweight/FlyweightCharacter.cpp

		Interpreter/Interpreter.cpp
		Interpreter/Interpreter_DSL.cpp

		Mediator/Mediator.cpp Mediator/Mediator.h
		Memento/Memento.cpp Memento/Memento.h
		Named_Parameter_Idiom/NamedParameter.cpp Named_Parameter_Idiom/NamedParameter.h
		ObjectPools/ObjectPool.cpp ObjectPools/ObjectPoolsExtended.cpp ObjectPools/ObjectPools.h
		Observer/Observer.cpp Observer/Observer.h
		Prototype/Prototype.cpp Prototype/Prototype.h
		Proxy/Document.cpp Proxy/CarProxy.cpp Proxy/Proxy.h
		Prototype/PrototypeDemoTwo.cpp
		Proxy/Subject.cpp
		Proxy/DatabaseProxy.cpp
		RAII/RAII.cpp
		Multiton/Multiton.cpp
		Singleton/Singleton.cpp
		Singleton/SingletonCRTP.cpp
		ExecutorAdapter/ExecutorAdapter.cpp

		State/state.cpp
		State/ClimateControl.cpp
		State/TCPStateMachine.cpp
		State/TCPStateMachine_Visitor.cpp
		State/StaticTransitionTable.cpp

		Strategy/Strategy.cpp
		Visitor/Visitor.cpp
		Visitor/StockVisitor.cpp
		Visitor/DynamicComponentsVisitor.cpp
		Builder/HtmlBuilder.cpp

		TypeErasure/TypeErasure.cpp
		TypeErasure/TypeErasure_CallOperator.cpp
		TypeErasure/TypeErasure_Simple.cpp
		TypeErasure/TypeErasure_Two.cpp
		TypeErasure/Function.cpp

		CopyAndSwap/CopyAndSwap.cpp
		TagDispatching/TagDispatching.cpp
		TagDispatching/TagDispatching_RegisterIO.cpp
		Policy/Policy.cpp
		Policy/Policy.cpp
		Policy/CheckingPolicy.cpp
		Iterator/Iterator.cpp
		Builder/UserBuilder.cpp
		RAII/RAII.cpp
		VirtualConstructor/VirtualConstructor.cpp
		TemplateMethod/TemplateMethod.cpp
		Adapter/BaseAdapter.cpp Adapter/GoodExample.cpp
		Decorator/ShapeDecorator.cpp
		LazyInitialization/LazyInitialization.cpp
		Lazy_Computation/LazyComputation.cpp
		Iterator/RangeIterator.cpp
		Mediator/ChatMediator.cpp
		Observer/ObserverBasic.cpp
		TemplateMethod/TemplateMethod_ExampleTwo.cpp
		Observer/ObserverMediator.cpp
		TemplateMethod/TemplateMethod_ExampleThree.cpp
		Visitor/DynamicComponentsVisitor.cpp
		Visitor/DynamicComponentsVisitor.cpp
		Visitor/DynamicComponentsVisitor.cpp
		Observer/ObserverSubject.cpp
		Visitor/CarVisitor.cpp

		SignalSlot/SignalSlot.cpp
		SignalSlot/SignalSlotBasic.cpp
		SignalSlot/SignalSlotAdvanced.cpp
		SignalSlot/SignalSlotTrading.cpp

		PImpl/PImpl.cpp
		PImpl/PImplDemo1.cpp
		PImpl/PImplDemo2.cpp

		ImmutableObjects/ImmutableObjects.cpp

		Monostate/Monostate.cpp
		NVI/NVI_SimpleExample.cpp
		Decorator/MoneyTaxesDecoratorOne.cpp
		Decorator/MoneyTaxesDecoratorTwo.cpp
		Observer/LambdaObserver.cpp
		MVC/ModelViewController.cpp
		DependencyInjection/DependencyInjection.cpp
		Adapter/ChargingPhoneAdapter.cpp
		Adapter/ChargingPhoneAdapter.cpp
		Decorator/WindowDecorator.cpp
        TypeID/TypeID.cpp
		AccessToken/AccessToken.cpp
		Passkey_Idiom/PasskeyIdiom.cpp
		Passkey_Idiom/PasskeyTemplate.cpp
		FactoryClasses/FactoryClasses.cpp

		ClassVariantStateMachine/ClassVariantStateMachine.cpp
		DoubleBuffering/DoubleBuffering.cpp
)

target_include_directories(${PROJECT_NAME} PUBLIC "${CMAKE_SOURCE_DIR}/Utilities")
target_link_directories(${PROJECT_NAME} PUBLIC "${CMAKE_BINARY_DIR}/Utilities")

TARGET_LINK_LIBRARIES(${PROJECT_NAME}
		utils
		pthread
)