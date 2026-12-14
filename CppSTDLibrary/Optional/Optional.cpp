/**============================================================================
Name        : Optional.cpp
Created on  : 19.08.2024
Author      : Andrei Tokmakov
Version     : 1.0
Copyright   : Your copyright notice
============================================================================**/

#include <iostream>
#include <string>
#include <cassert>
#include <complex>
#include <list>
#include <utility>
#include <vector>
#include <optional>
#include <functional>
#include <algorithm>
#include <format>
#include <iomanip>

#include "../Helpers/Helpers.h"
#include "Optional.hpp"


namespace
{
	using Integer = Helpers::Wrapper<int, true>;

    using namespace std::string_literals;
    using namespace std::string_view_literals;
}


namespace Optional
{
	template<typename T>
	std::ostream& operator<<(std::ostream& stream, const std::vector<T>& vect)
	{
		for (const auto& v : vect)
			stream << v << " ";
		return stream;
	}

	class UserName
	{
		std::string mName;

	public:
		explicit UserName(std::string str) : mName(std::move(str)) {
			std::cout << "UserName::UserName(\'";
			std::cout << mName << "\')\n";
		}

		~UserName() {
			std::cout << "UserName::~UserName(\'";
			std::cout << mName << "\')\n";
		}
	};


	struct UserRecord
	{
		UserRecord(std::string  name,
			const std::optional<std::string>& nick,
			const std::optional<int> age) : mName{std::move( name )}, mNick{ nick }, mAge{ age } {
		}

		friend std::ostream& operator<< (std::ostream& stream, const UserRecord& user);

	private:
		std::string mName;
		std::optional<std::string> mNick;
		std::optional<int> mAge;
	};

	std::ostream& operator << (std::ostream& stream, const UserRecord& user)
	{
		stream << user.mName << ' ';
		if (user.mNick) {
			stream << *user.mNick << ' ';
		}
		if (user.mAge)
			stream << "age of " << *user.mAge;
		return stream;
	}

	/////////////////////////////////////////////////////////////////////////////////

	std::optional<std::string> optional_from_string(const std::string& value) {
		return (false == value.empty()) ? std::optional<std::string>{value} : std::nullopt;
	}

	/** std::reference_wrapper may be used to return a reference. **/
	std::optional<std::reference_wrapper<std::string>> optional_reference_from_string(const std::string& value) {
		static std::string tmp = value;
		return (false == value.empty()) ? std::optional<std::reference_wrapper<std::string>>{tmp} : std::nullopt;
	}

	void OptionalCreation()
	{
		// empty:
		std::optional<int> oEmpty;
		constexpr std::optional<float> optional_float = std::nullopt;

		std::cout << "optional_float = " << optional_float.value_or(0) << std::endl;

		// direct:
		constexpr std::optional<int> optional_int(10);
		constexpr std::optional optional_int_deduced(10); // deduction guides


		std::cout << "optional_int = " << optional_int.value() << std::endl;
		std::cout << "optional_int_deduced = " << optional_int_deduced.value() << std::endl;


		// make_optional
		constexpr auto optional_double = std::make_optional(3.0);
		const auto optional_complex = std::make_optional<std::complex<double>>(3.0, 4.0);

		std::cout << "optional_double = " << optional_double.value() << std::endl;
		std::cout << "optional_complex = " << optional_complex.value() << std::endl;

		// in_place
		const std::optional<std::complex<double>> optional_complex_double{ std::in_place, 3.0, 4.0 };
		std::cout << "optional_complex_double = " << optional_complex_double.value() << std::endl;

		// will call vector with direct init of {1, 2, 3}
		std::optional<std::vector<int>> oVec(std::in_place, { 1, 2, 3 });

		// copy/assign:
		constexpr auto optional_int_copy = optional_int;
		std::cout << "optional_int_copy = " << optional_int_copy.value() << std::endl;
	}


	void Create_In_Place()
	{
		const std::optional<std::vector<int>> v( { 1, 2, 3 });
		std::cout << v.value() << std::endl;
	}

	std::optional<const char*> maybe_getenv(const std::string& variable)
	{
        if (const char* env_p = std::getenv(variable.data()))
            return env_p;
		return std::nullopt;
	}

	void ValueOR_Tests() {
		std::cout << maybe_getenv("PWD").value_or("(none)") << std::endl;
		std::cout << maybe_getenv("JAVA_HOME").value_or("(none)") << std::endl;
	}

	void OptionalCreation_Test2() {
		std::cout << "optional_from_string('') returned " << optional_from_string("").value_or("empty") << std::endl;
		std::cout << "optional_from_string('Some_Value') returned " << optional_from_string("Some_Value").value_or("empty") << '\n' << std::endl;

		// optional-returning factory functions are usable as conditions of while and if
		if (const auto str = optional_from_string("Some_Existing_Test_Value")) {
			std::cout << "optional_from_string('Some_Existing_Test_Value') returned " << *str << std::endl;
		}

		if (const auto str = optional_from_string("")) {
			std::cout << "optional_from_string('') returned " << *str << std::endl;
		}
		else {
			std::cout << "optional_from_string('') returned " << str.value_or("std::nullopt") << '\n' << std::endl;
		}

		if (const auto str = optional_reference_from_string("Srting_Value_(Reference)")) {
			// using get() to access the reference_wrapper's value
			std::cout << "optional_reference_from_string('Srting_Value_(Reference)') returned " << str->get() << std::endl;
			str->get() = "Mothra";
			std::cout << "modifying it changed...." << std::endl;
			std::cout << "The NEW value is " << str->get() << std::endl;
		}

		std::cout << std::endl;

		auto opt_var = optional_from_string("Some_new_test_string_value");
		std::cout << "opt_var = " << opt_var.value() << ".   Updating to NEW_VALUE" << std::endl;
		opt_var.emplace("NEW_VALUE");
		std::cout << "opt_var = " << opt_var.value() << std::endl;
	}

	void GetParamValue() {
		// by operator*
		std::optional<int> optional_int = 12;
		std::cout << "optional_int " << *optional_int << std::endl;

		// by value()
		std::optional<std::string> optional_string_ok("hello");
		std::optional<std::string> optional_string_null = std::nullopt;

		try {
			std::cout << "option_string_ok = " << optional_string_ok.value() << std::endl;
		}
		catch (const std::bad_optional_access& exc) {
			std::cout << exc.what() << std::endl;
		}
		try {
			std::cout << "optional_string_null = " << optional_string_null.value() << std::endl;
		}
		catch (const std::bad_optional_access& exc) {
			std::cout << exc.what() << std::endl;
		}

		// by value_or()
		constexpr std::optional<double> optional_double; // empty
		std::cout << "option_double = " << optional_double.value_or(10.3) << std::endl;


		std::cout << "Is 'optional_string_null' has real value : " << optional_string_null.has_value() << std::endl;
	}


	std::optional<std::string> getOptString(const bool ok = false, const std::string& value = "") {
		return true == ok ? std::make_optional<std::string>(value) : std::nullopt;
	}
	
	void GetParamValue_ByPtr() {
		if (const auto result = getOptString(true, "SomeTestValue"); result) {
			std::cout << *result << std::endl;
		} else {
			std::cout << "Value is no set" << std::endl;
		}

		if (const auto result = getOptString(); result) {
			std::cout << *result << std::endl;
		} else {
			std::cout << "Value is no set" << std::endl;
		}
	}

	void CheckParamValue() {
		const std::list<std::string> values = { "SOME_VALUE", "" };

		std::cout << "New style: " << std::endl;

		for (const std::string& val : values) {
			if (auto ostr = optional_from_string(val); ostr)
				std::cout << "ostr " << *ostr << std::endl;
			else
				std::cout << "ostr is null" << std::endl;
		}

		// Old Style:

		std::optional<std::string> ostr;
		for (const std::string& val : values) {
			if (std::nullopt != (ostr = optional_from_string(val)))
				std::cout << "ostr " << *ostr << std::endl;
			else
				std::cout << "ostr is null" << std::endl;
		}
	}

	void ChangeOptParamValue() {
		std::optional<UserName> oEmpty;

		std::cout << "\n>>    emplace('Steve')" << std::endl;
		oEmpty.emplace("Steve");

		std::cout << "\n>>    emplace('Mark')" << std::endl;
		oEmpty.emplace("Mark");

		std::cout << "\n>>    reset()" << std::endl;
		oEmpty.reset(); // ~Mark() invoked
		// Same as oEmpty = std::nullopt;

		std::cout << "\n>>    emplace('Fred')" << std::endl;
		oEmpty.emplace("Fred");


		std::cout << "\n>>    oEmpty = UserName('Joe')" << std::endl;
		oEmpty = UserName("Joe");
	}

	void CompareValues()
	{
		constexpr std::optional<int> oEmpty;
		constexpr std::optional<int> oTwo(2);
		constexpr std::optional<int> oTen(10);

		std::cout << std::boolalpha;
		std::cout << (oTen > oTwo) << std::endl;
		std::cout << (oTen < oTwo) << std::endl;
		std::cout << (oEmpty < oTwo) << std::endl;
		std::cout << (oEmpty == std::nullopt) << std::endl;
		std::cout << (oTen == 10) << std::endl;

		// We should get crashed here
		assert(oTen != 10);
	}


	void UserWithOptionalName()
	{
		const UserRecord tim{ "Tim", "SuperTim", 16 };
		const UserRecord nano{ "Nathan", std::nullopt, std::nullopt };

		std::cout << tim << "\n";
		std::cout << nano << "\n";
	}


	std::optional<int> ParseInt(const std::string_view str)
	{
		try {
			return std::stoi(str.data());
		}
		catch (...) {
			std::cout << "cannot convert '" << str << "' to int!" << std::endl;
		}
		return std::nullopt;
	}

	void Options_ParseIntTest()
	{
		using namespace std::string_view_literals;

		for (const auto& [first, second]: std::array<std::pair<std::string_view, std::string_view>, 2>{
			std::pair{"2"sv, "3"sv}, std::pair{"2"sv, "A"sv}})
		{
			const std::optional<int> oFirst = ParseInt(first);
			if (const std::optional<int> oSecond = ParseInt(second); oFirst && oSecond)
			{
				std::cout << *oFirst << " + " << *oSecond << " = " << *oFirst + *oSecond << "\n";
			}
		}
	}

	void ChangeValues()
	{
		std::cout << "----------------------- Test #1 ------------------------\n" << std::endl;
		{
			std::optional<Integer> optInteger = std::make_optional<Integer>(111);
		}

		std::cout << "\n----------------------- Test #2 ------------------------\n" << std::endl;
		{
			std::optional<Integer> optInteger = std::make_optional<Integer>(Integer(222));
		}

		std::cout << "----------------------- Test #3 (Emplace) ------------------------\n" << std::endl;
		{
			std::optional<Integer> optInteger = std::make_optional<Integer>(111);
			optInteger.emplace(222);
		}

		std::cout << "----------------------- Test #4 (Swap) ------------------------\n" << std::endl;
		{
			std::optional<Integer> optInteger1 = std::make_optional<Integer>(111);
			std::optional<Integer> optInteger2 = std::make_optional<Integer>(222);
			optInteger1.swap(optInteger2);

		}
	}

	std::optional<std::reference_wrapper<std::string>> GetOptStr() {
		std::string test = "123456789";
		std::optional<std::reference_wrapper<std::string>> result;
		result.emplace(test);

		std::cout << "has values: " << std::boolalpha << result.has_value() << std::endl;
		if (true == result.has_value()) {
			std::cout << "Value: " << result.value().get() << std::endl;
		}

		return result;
	}

	void Optional_Reference_Wrapper()
	{
		const std::optional<std::reference_wrapper<std::string>> result = GetOptStr();
		std::cout << "has values: " << std::boolalpha << result.has_value() << std::endl;
		if (true == result.has_value()) {
			std::cout << "Value: " << result.value().get() << std::endl;
		}
	}

	////////////////////////////////////////////////////////////////////////


	struct Point
	{
		Point(const int a, const int b) : x(a), y(b) { }
		int x { 0 };
		int y { 0 };
	};


	void Construct_IN_PLACE()
	{
		std::optional<Point> opt1{ std::in_place, 0, 0 };

		[[maybe_unused]]
		std::optional<Point> opt = std::make_optional<Point>(0, 0);
	}

	////////////////////////////////////////////////////////////////////////


	void VariousTests() {
		
		/*
		if (auto result = getOptString(true); result) {
			std::cout << *result << std::endl;
		}
		*/

		{
			std::optional<Integer> ineger (1);
		}
	}
}

namespace Optional::Applications {

	std::optional<std::string> GetEnvironmentVariable(const std::string& variable) {
        return getenv(variable.data());
	}

	void ReadEnvironment() {

		for (const auto& name : {"Path", "SystemRoot", "OS", "GGGG"}) {
			std::optional<std::string> pathEnv = GetEnvironmentVariable(name);
			std::cout << name <<  " = " << pathEnv.value_or("None") << "\n" << std::endl;
		}
	}
}



namespace Optional::Move_Optional_Test
{
	std::optional<Integer> getInt(int v)
	{
		return std::make_optional<Integer>(v);
	}

	void firstHandler(Integer&& integer) {
		auto res = std::move(integer);
		std::cout << res << std::endl;
	}

	void secondHandler(Integer&& integer) {
		auto res = std::move(integer);
		std::cout << res << std::endl;
	}

	void moveFromOptional_BAD__Error()
	{
		std::optional<Integer> optInt = getInt(1);

		if (optInt.has_value())                              // move the value to avoid copying
			firstHandler(std::move(optInt.value()));   // from here onwards opt doesn't have a value

		if (optInt.has_value())                              // true, unexpected!  <-----
			secondHandler(std::move(optInt.value()));  // move again!  in reality f2 got an empty/garbage T

		/** Output:
		 * 1
		 * 0
		 */
	}

	void moveFromOptional_OK()
	{
		std::optional<Integer> optInt = getInt(1);

		if (optInt.has_value())
			firstHandler(std::move(optInt).value());

	}
}

namespace Optional::Optional_of_Reference
{
	struct  Cat
	{

	};

	void create_and_assign()
	{
		// Not supported by compiler
#if 0
		Cat fynn, loki;
		std::optional<Cat&> maybeCat {fynn};
		maybeCat = fynn;
#endif
	}
}

namespace Optional
{
	template<typename Func>
	struct LazyGetter final
	{
		template<typename Ty>
		operator Ty() const {
			return initializer();
		}

		Func initializer;
	};

	Integer computeValue() {
		return Integer { 222 };
	}

	void Value_Or__Lazy()
	{
		{
			const std::optional<Integer> optInt {111};
			std::cout << optInt.value_or(computeValue()).getValue() << std::endl;
		}
		std::cout << std::string(120, '=') << std::endl;
		{
			const std::optional<Integer> optInt {111};
			std::cout << optInt.value_or(LazyGetter { computeValue }).getValue() << std::endl;
		}
	}

	/*
	Wrapper<i,true>(111)
	Wrapper<i,true>(222)
	Wrapper<i,true>(111) [Copy constructor]
	111
	~Wrapper<i,true>(111)
	~Wrapper<i,true>(222)
	~Wrapper<i,true>(111)
	========================================================================================================================
	Wrapper<i,true>(111)
	Wrapper<i,true>(111) [Copy constructor]
	111
	~Wrapper<i,true>(111)
	~Wrapper<i,true>(111)
	*/
}

void Optional::TestAll()
{
    // Custom_Optional::TestAll();
    Monadic_Operations::TestAll();

	// OptionalCreation();
	// OptionalCreation_Test2();
	// Create_In_Place();

	// GetParamValue();
	// GetParamValue_ByPtr();

	// CheckParamValue();
	// ChangeOptParamValue();
	// CompareValues();
	// UserWithOptionalName();
	// Options_ParseIntTest();

	// ValueOR_Tests();
	// Value_Or__Lazy();
	// ChangeValues();

	// Optional_Reference_Wrapper();

	// VariousTests();

	// Applications::ReadEnvironment();

	// Optional_of_Reference::create_and_assign();

	// Move_Optional_Test::moveFromOptional_BAD__Error();
	// Move_Optional_Test::moveFromOptional_OK();
};

