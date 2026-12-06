/**============================================================================
Name        : ClassVariantStateMachine.cpp
Created on  : 06.12.2026
Author      : Andrei Tokmakov
Version     : 1.0
Copyright   : Your copyright notice
Description : ClassVariantStateMachine.cpp
============================================================================**/

#include "ClassVariantStateMachine.hpp"


#include <iostream>
#include <print>
#include <expected>
#include <variant>
#include <utility>

namespace
{
    using namespace std::string_view_literals;
    using Handle = int32_t;

    // Simulate OS TCP/IP stack --> returns socket handle
    [[nodiscard]]
    Handle getSocketNextFd() noexcept
    {
        static Handle nextHandle{0};
        return ++nextHandle;
    }
}

namespace class_variant_state_machine
{
    class NetworkConnection
    {
    public:
        enum class Error: uint8_t {
            InvalidState,
            ConnectionFailed
        };

        explicit NetworkConnection(std::string serverAddress,
                              const std::uint16_t port):
            connState { Idle{
                .serverAddress = std::move(serverAddress),
                .port = port
            }}
        {

        }

        // idle -> connecting
        [[nodiscard]]
        std::expected<void, Error> connect()
        {
            if (const auto* state = std::get_if<Idle>(&connState))
            {
                connState = Connecting {
                    .serverAddress = state->serverAddress,
                    .port = state->port
                };

                std::println("Connection initiated");
                return {};
            }

            return std::unexpected(Error::InvalidState);
        }

        // connecting -> connected
        [[nodiscard]]
        std::expected<void, Error> establish()
        {
            if (const Connecting* state = std::get_if<Connecting>(&connState)) {
                connState = Connected { *state };
                return {};
            }

            return std::unexpected(Error::InvalidState);
        }

        // connected -> closed
        [[nodiscard]]
        std::expected<void, Error> disconnect()
        {
            if (const Connected* state = std::get_if<Connected>(&connState)) {
                connState = Closed{
                    .statistics = state->statistics
                };

                return {};
            }

            return std::unexpected(Error::InvalidState);
        }

        [[nodiscard]]
        std::expected<void, Error> send(const std::string_view message)
        {
            if (Connected* state = std::get_if<Connected>(&connState))
            {
                state->socket.send(message);
                state->statistics.bytesSent += message.size();
                ++state->statistics.messagesSent;
                return {};
            }

            return std::unexpected(Error::InvalidState);
        }

        [[nodiscard]]
        std::size_t sentMessages() const
        {
            return std::visit([]<typename Ty>(const Ty& state) -> std::size_t {
                if constexpr (requires { state.statistics.messagesSent; }) {
                    return state.statistics.messagesSent;
                }
                return 0UZ;
            }, connState );
        }

        [[nodiscard]]
        std::size_t sentBytes() const
        {
            return std::visit([]<typename Ty>(const Ty& state) -> std::size_t {
                if constexpr (requires { state.statistics; }) {
                    return state.statistics.bytesSent;
                }
                return 0UZ;
            }, connState);
        }


        void printState() const
        {
            std::visit([]<typename Ty>(const Ty&) {
                using Type = std::decay_t<Ty>;
                if constexpr (std::is_same_v<Type, Idle>) {
                    std::println("State: IDLE");
                }
                else if constexpr (std::is_same_v<Type, Connecting>) {
                    std::println("State: CONNECTING");
                }
                else if constexpr (std::is_same_v<Type, Connected>) {
                    std::println("State: CONNECTED");
                }
                else if constexpr (std::is_same_v<Type, Closed>) {
                    std::println("State: CLOSED");
                }
            }, connState );
        }

        [[nodiscard]]
        static std::string_view getErrorMessage(const Error error) noexcept
        {
            switch (error) {
                case Error::InvalidState:
                    return "Operation is not allowed in current state"sv;

                case Error::ConnectionFailed:
                    return "Connection failed"sv;
            }

            return "Unknown error"sv;
        }

    private:

        class Socket
        {
        public:
            explicit Socket(const std::string_view serverAddress,
                            const std::uint16_t port) :
                sHandle{getSocketNextFd()}
            {
                std::println("Socket {} connected to {}:{}", sHandle, serverAddress, port);
            }

            ~Socket()
            {
                if (sHandle >= 0) {
                    std::println("Closing socket {}", sHandle);
                }
            }

            Socket(const Socket&) = delete;
            Socket& operator=(const Socket&) = delete;

            Socket(Socket&& other) noexcept : sHandle { std::exchange(other.sHandle, InvalidHandle)}
            {
            }


            Socket& operator=(Socket&& other) noexcept
            {
                if (this == &other) {
                    return *this;
                }

                if (InvalidHandle != sHandle) {
                    std::println("Closing socket {}", sHandle);
                }

                sHandle = std::exchange(other.sHandle, InvalidHandle);
                return *this;
            }

            void send(const std::string_view message) {
                std::println("Sending: {}", message);
            }

        private:

            static constexpr Handle InvalidHandle { -1 };

            Handle sHandle { InvalidHandle };
        };

        struct Statistics
        {
            std::size_t messagesSent { 0UZ };
            std::size_t bytesSent { 0UZ };
        };

        // State 1: Object created, connection not initiated.
        struct Idle
        {
            std::string serverAddress;
            std::uint16_t port { 0 };
        };

        // State 2: Connection initiated, waiting for establishment.
        struct Connecting
        {
            std::string serverAddress{};
            std::uint16_t port { 0 };
        };

        // State 3: Connection established.
        struct Connected
        {
            explicit Connected(const Connecting& state) : socket{state.serverAddress, state.port}
            {
            }

            Statistics statistics{};
            Socket socket;
        };

        // State 4: Connection permanently closed.
        struct Closed
        {
            Statistics statistics{};
        };

        using state_t = std::variant<
            Idle,
            Connecting,
            Connected,
            Closed
        >;

        state_t connState;
    };

    template<typename T>
    void check_result(const std::expected<T, NetworkConnection::Error>& result)
    {
        if (!result) {
            std::print(std::cerr , "Error: {}\n", NetworkConnection::getErrorMessage(result.error()));
        }
    }
}



void class_variant_state_machine::TestAll()
{
    NetworkConnection connection{"example.com", 443};

    // Initial state
    connection.printState();

    // idle -> connecting
    std::cout << "\n--- Initiating connection ---\n";

    check_result(connection.connect());

    connection.printState();

    // connecting -> connected
    std::cout << "\n--- Establishing connection ---\n";

    check_result(connection.establish());

    connection.printState();

    // Sending messages
    std::cout << "\n--- Sending messages ---\n";

    check_result(connection.send("Hello"));
    check_result(connection.send("World"));
    check_result(connection.send("C++23"));

    // Statistics

    std::cout << "\n--- Statistics ---\n";
    std::cout << "Messages sent: " << connection.sentMessages() << '\n';
    std::cout << "Bytes sent: " << connection.sentBytes() << '\n';

    // connected -> closed

    std::cout << "\n--- Disconnecting ---\n";
    check_result(connection.disconnect());

    connection.printState();

    // Final statistics
    std::cout << "\n--- Final statistics ---\n";
    std::cout << "Messages sent: " << connection.sentMessages() << '\n';
    std::cout << "Bytes sent: " << connection.sentBytes() << '\n';

    // --------------------------------------------------------
    // Invalid operation
    // --------------------------------------------------------

    std::cout << "\n--- Attempting to send after disconnect ---\n";
    check_result(connection.send("This message will not be sent"));

    // Invalid transition
    std::cout << "\n--- Attempting to connect again ---\n";
    check_result(connection.connect());
}
