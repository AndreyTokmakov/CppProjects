/**============================================================================
Name        : Monadic_Operations.cpp
Created on  :
Author      : Andrei Tokmakov
============================================================================**/

#include <iostream>
#include <string>
#include <complex>
#include <list>
#include <utility>
#include <vector>
#include <optional>
#include <functional>
#include <algorithm>
#include <format>
#include <iomanip>
#include <print>

using namespace  std::string_literals;

#include "../Helpers/Helpers.h"
#include "Optional.hpp"

namespace Optional::MonadicOperations
{
    const std::unordered_map<int, std::string> cache {
            {1, "I"},
            {2, "II"},
            {3, "III"},
            {4, "IV"},
            {5, "V"},
    };

    const std::unordered_map<int, std::string> database {
            {1, "I"},
            {2, "II"},
            {3, "III"},
            {4, "IV"},
            {5, "V"},
            {6, "VI"},
            {7, "VII"},
            {8, "VIII"},
            {9, "IX"},
            {10, "X"},
    };

	std::optional<std::string> getUserInput()
	{
		std::string input;
		std::cout << "Enter your name: ";
		std::getline(std::cin, input);
		if (input.empty())
			return std::nullopt;
		return input;
	}

    std::optional<std::string> getFromCache(const int key)
    {
	    if (const auto iter = cache.find(key); cache.end() != iter)
            return std::make_optional<std::string>(iter->second);
        return std::nullopt;
    }

    std::optional<std::string> getFromDatabase(const int key)
    {
	    if (const auto iter = database.find(key); database.end() != iter)
            return std::make_optional<std::string>(iter->second);
        return std::nullopt;
    }

    std::optional<std::string> decorate(const std::string& str)
    {
        return std::format("[{}]", str);
    }

    std::string toUpper(const std::string& str) {
        std::string tmp {str};
        std::transform(tmp.begin(), tmp.end(), tmp.begin(), ::toupper);
        return tmp;
    }

    template<typename Ty>
    std::ostream& operator<<(std::ostream& stream, const std::optional<Ty>& opt)
    {
        if (opt.has_value())
            stream << opt.value();
        else
            stream <<  "NullOpt";
        return stream;
    }

    std::optional<int> getAge(int v)
    {
        if (100 > v)
            return std::make_optional<int>(v);
        return std::nullopt;
    }

    void OrElse_Test()
    {
        for (int val: {3, 7})
        {
            const std::optional<std::string> result = getFromCache(val)
                    .or_else([&]() { return getFromDatabase(val); });

            std::cout << val << " --> " << result << std::endl;
        }

        std::cout << std::endl;

        for (int val: {3, 7, 13})
        {
            const std::optional<std::string> result = getFromCache(val)
                    .or_else([&]() { return getFromDatabase(val); })
                    .or_else([&]() { return std::make_optional<std::string>("None"); });

            std::cout << val << " --> " << result << std::endl;
        }
    }

    void AndThen_Test()
    {
        for (const int val: {3, 7})
        {
            const std::optional<std::string> result = getFromCache(val)
                    .and_then(decorate);
            std::cout << val << " --> " << result << std::endl;
        }

        for (const int val: {3, 7})
        {
            const std::optional<std::string> result = getFromCache(val)
                    .and_then([](const std::string& str) { return std::make_optional<std::string>("OK"); });
            std::cout << val << " --> " << result << std::endl;
        }
    }

    /** Transform:
     *
     *      The transform operation is similar to and_then, but with a key difference:
     *      the function provided to transform returns a plain value, not an std::optional.
     *      This value is then wrapped in a new std::optional. If the original std::optional is empty,
     *      the function isn’t invoked, and an empty std::optional is returned.
     *
     *  Input Type:
     *
     *      The callable should accept a single argument.
     *      The type of this argument should match the type of the value contained within
     *      the std::optional on which transform() is called.
     *      Depending on the const-qualification and value category (lvalue/rvalue) of the std::optional,
     *      the callable might need to accept the argument as a const reference, non-const reference, or rvalue reference.
    */

    void Transform_Tests()
    {
        constexpr std::optional<int> optFive = 5;
        constexpr std::optional<int> optEmptyInt = std::nullopt;
        const std::optional<std::string> optString = std::make_optional<std::string>("qwerty"s);

        {
            const std::optional<int> squared = optFive.transform([](int x) { return x * x; });
            std::cout << optFive << " --> " << squared << std::endl;
        }

        {
            const std::optional<std::string> upperCase = optString.transform(toUpper);
            std::cout << optString << " --> " << upperCase << std::endl;
        }

        /** Transform from int --> int --> std::string **/
        {
            const std::optional<std::string> result = optFive
                .transform([](int optVal) { return optVal * optVal; })
                .transform([](int optVal) {
                    return std::to_string(optVal);
                });

            std::cout << optFive << " --> " << optFive.value() * optFive.value() << " --> "
                << std::quoted(result.value()) << std::endl;
        }

        /** Handle NULL_OPT values **/
        {
            const std::optional<int> result = optEmptyInt
                .transform([](int optVal) {
                    std::cout << "Will not be called" << std::endl;
                    return optVal * optVal;
                });

            std::cout << optEmptyInt << " --> " << result << std::endl;
        }


        // 5 --> 25
        // qwerty --> QWERTY
        // 5 --> 25 --> "25"
    }

    void OrElse_Transform()
    {
		for (const int age: {10, 56, 123})
		{
			const int value = getAge(age)
				.or_else([]() { return std::make_optional<int>(18); })
				.transform([](const int v) { return v + 1; }).value();
			std::cout << value << std::endl;
		}
    }


	void Transform_UserInput()
	{
		const std::optional<std::string> result = getUserInput()
			.transform([](std::string name) {
				std::transform(name.begin(), name.end(), name.begin(), ::toupper);
				return name;
			})
			.and_then([](const std::string& name) {
				if (name == "ADMIN")
					return std::optional<std::string>("Welcome, Admin!");
				return std::optional<std::string>("Hello, " + name + "!");
			})
			.or_else([] {
				return std::optional<std::string>("No input provided.");
			});

		std::cout << *result << "\n";
	}

}


namespace Optional::MonadicOperations_2
{
	struct User
	{
		int id { -1 };
		std::string name;
		std::string email;
	};

	struct SuperUser
	{
		int id { -1 };
		std::string name;
		std::string email;
	};

	std::ostream& operator<<(std::ostream& stream, const User& user) {
		return stream <<  "User { id: " << user.id << ", name: "
			          << user.name << ", email: " << user.email << " }";
	}


	std::ostream& operator<<(std::ostream& stream, const SuperUser& superUser) {
		return stream <<  "SuperUser { id: " << superUser.id << ", name: "
					  << superUser.name << ", email: " << superUser.email << " }";
	}

	std::ostream& operator<<(std::ostream& stream, const std::optional<std::string>& strOpt) {
		return stream << strOpt.value_or("None");
	}

	std::optional<User> createUser(std::string name, std::string email, const int id = - 1)
	{
		if (id == -1)
			return std::nullopt;
		return std::make_optional<User>(User {
            .id    = id,
            .name  = std::move(name),
            .email = std::move(email)
        });
	}

	/*std::optional<SuperUser> createSuperUser(std::string name, std::string email, const int id = - 1)
	{
		if (id == -1)
			return std::nullopt;
		return std::make_optional<SuperUser>(SuperUser {id, std::move(name), std::move(email)});
	}*/

	void Transform_Optional_User_to_Optional_String()
	{
		const std::optional<User> user = createUser("admin", "admin@gmail.com", 1);

		const std::optional<std::string> name = user.and_then([](const User& usr) {
			std::cout << "Transforming " << usr << " --> std::optional<std::string>{" << usr.name << "}" << std::endl;
			return std::make_optional<std::string>(usr.name);
		});

		std::cout << name << std::endl;
	}

	void Transform_Optional_User_to_Optional_String_NullOpt()
	{
		const std::optional<User> user = createUser("admin", "admin@gmail.com", -1);

		const std::optional<std::string> name = user.and_then([](const User& usr)
        {
            /** Will not be called since 'user' == std::nullopt **/
			std::cout << "Transforming " << usr << " --> std::optional<std::string>{" << usr.name << "}" << std::endl;
			return std::make_optional<std::string>();
		});

		std::cout << name << std::endl;
	}


	void Transform_Optional_User_to_String_and_to_SuperUser()
	{
		const std::optional<User> user = createUser("admin", "admin@gmail.com", 1);
		std::cout << user.value() << std::endl;

		const std::optional<std::string> name = user.and_then([](const User& usr) {
			std::cout << "\tTransforming " << usr << " --> std::optional<std::string>{" << usr.name << "}" << std::endl;
			return std::make_optional<std::string>(usr.name);
		});

		std::cout << name << std::endl;

		const std::optional<SuperUser> optSuperUser = name.transform([](const std::string& userName)
		{
			std::cout << "\tCreating SuperUser {name: " << userName << "}" << std::endl;
			return SuperUser { 0, userName, "" };
		});

		std::cout << optSuperUser.value() << std::endl;
	}
}


namespace Optional::Order_Processing
{
	struct Order
	{
		std::uint64_t id;
		std::int64_t price;
		bool active;
	};

	std::optional<Order> findOrder(const std::uint64_t id)
	{
		if (id == 100) {
			return Order { .id = 100, .price = 105'500, .active = true };
		}
		return std::nullopt;
	}

	std::optional<std::int64_t> getPrice(const Order& order)
	{
		if (!order.active) {
			return std::nullopt;
		}
		return order.price;
	}

	std::string formatPrice(const std::int64_t price)
	{
		return std::to_string(price);
	}

	void run()
	{
		const auto result = findOrder(100)
			.and_then(getPrice)
			.transform(formatPrice)
			.or_else([] { return std::optional<std::string>{"N/A"}; });

		if (result) {
			std::println("Price: {}", *result);
		}
	}
}


namespace Monadic_Operations::Database_Fetcher
{
	namespace
	{
		std::optional<std::int32_t> getValue()
		{
			std::println("[Primary] Trying to get value...");
			return std::nullopt;
		}

		std::optional<std::int32_t> getFromCache()
		{
			std::println("[Cache] Trying to get value...");
			return 100;
		}

		std::optional<std::int32_t> getFromDatabase()
		{
			std::println("[Database] Trying to get value...");
			return 200;
		}

		std::optional<std::int32_t> getDefaultValue()
		{
			std::println("[Default] Returning default value...");
			return 42;
		}
	}

	void run()
	{
		const auto result = getValue()
			.or_else(getFromCache)
			.or_else(getFromDatabase)
			.or_else(getDefaultValue);

		if (result.has_value())
			std::println("\nResult: {}", *result);
		else
			std::println("\nValue not found");
	}
}

void Monadic_Operations::TestAll()
{
	using namespace Optional;

	/*
    MonadicOperations::OrElse_Test();
    MonadicOperations::AndThen_Test();
    MonadicOperations::Transform_Tests();
    MonadicOperations::OrElse_Transform();
    MonadicOperations::Transform_UserInput();

    MonadicOperations_2::Transform_Optional_User_to_Optional_String();
    MonadicOperations_2::Transform_Optional_User_to_Optional_String_NullOpt();
    MonadicOperations_2::Transform_Optional_User_to_String_and_to_SuperUser();
    */

	// Order_Processing::run();
	Database_Fetcher::run();
}
