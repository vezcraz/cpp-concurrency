#include <iostream>
#include <thread>
#include <string>
#include <functional>

// Simple function that concatenates strings and modifies a result
void concat_strings(std::string const& a, std::string const& b, std::string& result)
{
    result = a + " " + b;
    std::cout << "Result: " << result << "\n";
}

int main()
{
    std::string result;
    
    // Example 1: Using std::bind WITH std::ref (CORRECT)
    std::cout << "=== Example 1: std::bind WITH std::ref ===\n";
    result = "initial";
    auto bound_func = std::bind(concat_strings, "Hello", "World", std::ref(result));
    bound_func();
    std::cout << "Result was modified: " << result << "\n\n";
    
    // Example 2: Using std::bind WITHOUT std::ref (copies the string)
    std::cout << "=== Example 2: std::bind WITHOUT std::ref ===\n";
    result = "initial";
    auto bound_func_copy = std::bind(concat_strings, "Hello", "World", result);
    bound_func_copy();
    std::cout << "Result was NOT modified: " << result << " (still 'initial')\n\n";
    
    // Example 3: std::thread WITH std::ref (CORRECT)
    std::cout << "=== Example 3: std::thread WITH std::ref ===\n";
    result = "initial";
    std::thread t1(concat_strings, "Thread", "Example", std::ref(result));
    t1.join();
    std::cout << "Result was modified: " << result << "\n\n";
    
    // Example 4: std::thread WITHOUT std::ref (won't compile - try uncommenting)
    std::cout << "=== Example 4: std::thread WITHOUT std::ref ===\n";
    std::cout << "This won't compile because concat_strings expects a reference:\n";
    std::cout << "// std::thread t2(concat_strings, \"Won't\", \"Compile\", result);\n";
    std::cout << "Error: cannot bind rvalue to non-const reference\n\n";
    
    // Example 5: Placeholders with std::ref
    std::cout << "=== Example 5: Placeholders WITH std::ref ===\n";
    result = "initial";
    using namespace std::placeholders;
    auto partial_func = std::bind(concat_strings, _1, "Bind", std::ref(result));
    partial_func("Using");
    std::cout << "Result was modified: " << result << "\n\n";

// ---------------------------------------------------------------------------------------------------

    // Example 7: Member function with std::bind
    std::cout << "=== Example 7: Member function with std::bind ===\n";
    class Printer {
    public:
        void print_message(std::string const& prefix, std::string const& msg) {
            std::cout << prefix << ": " << msg << "\n";
        }
        
        void set_value(int val) {
            value = val;
            std::cout << "Value set to: " << value << "\n";
        }
        
        int value = 0;
    };
    
    Printer printer;
    // For member functions, first argument must be the object (this pointer)
    auto bound_member = std::bind(&Printer::print_message, &printer, "Message", "Hello from bind");
    bound_member();
    
    // Can also use with placeholders
    auto bound_set = std::bind(&Printer::set_value, &printer, _1);
    bound_set(42);
    std::cout << "Printer value: " << printer.value << "\n\n";
    
    // Example 8: Member function with std::thread
    std::cout << "=== Example 8: Member function with std::thread ===\n";
    Printer printer2;
    // Direct member function call with std::thread (no std::bind needed)
    std::thread t3(&Printer::print_message, &printer2, "Thread", "Hello from thread");
    t3.join();
    
    std::thread t4(&Printer::set_value, &printer2, 99);
    t4.join();
    std::cout << "Printer2 value: " << printer2.value << "\n";
    
    return 0;
}

/*
std::bind pre-binds arguments to a function, creating a callable object.

Key points:
- std::bind copies arguments (like std::thread does)
- Use std::ref() for reference parameters (just like with std::thread)
- std::placeholders::_1, _2, etc. let you defer some arguments
- For threads, direct calls are usually simpler than std::bind

Member functions:
- First argument must be a pointer to the object (&obj)
- Use &ClassName::method_name to get the member function pointer
- Syntax: std::bind(&Class::method, &object, args...)
- Same syntax works with std::thread: std::thread t(&Class::method, &object, args...)
*/
