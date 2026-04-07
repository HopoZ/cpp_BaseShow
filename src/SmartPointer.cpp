#include <print>
#include <memory>
#include <string>

class Book {
public:
    std::string title;

    Book(std::string t) : title(t) {
        std::print("--- [CONSTRUCTOR] Book '{}' Created ---\n", title);
    }

    ~Book() {
        std::print("--- [DESTRUCTOR] Book '{}' Destroyed ---\n", title);
    }
};

void uniqueExample() {
    std::print("\n>>> Starting unique_ptr Example\n");
    auto myBook = std::make_unique<Book>("C++ 23 Guide");


    auto movedBook = std::move(myBook);

    if (!myBook) {
        std::print("Result: myBook is now null. movedBook now owns the resource.\n");
    }
    std::print("Exiting uniqueExample scope...\n");
}

void sharedExample() {
    std::print("\n>>> Starting shared_ptr Example\n");
    auto s1 = std::make_shared<Book>("The Great Gatsby");

    std::print("Initial Reference count: {}\n", s1.use_count());
    {
        auto s2 = s1;
        std::print("Reference count inside nested block: {}\n", s1.use_count());
    }

    std::print("Reference count after nested block: {}\n", s1.use_count());
    std::print("Exiting sharedExample scope...\n");
}



void weakExample() {
    std::print("\n>>> Starting weak_ptr Example\n");
    auto shared = std::make_shared<Book>("1984");
    std::weak_ptr<Book> observer = shared;

    if (auto locked = observer.lock()) {
        std::print("Observer successfully locked and sees: {}\n", locked->title);
    }

    std::print("Manually resetting the shared_ptr...\n");
    shared.reset();

    if (observer.expired()) {
        std::print("Result: The book is gone. Weak pointer 'observer' is now expired.\n");
    }
}



int main() {
    std::print("=== SMART POINTER DEMONSTRATION (C++23) ===\n");

    uniqueExample();
    sharedExample();
    weakExample();

    std::print("\n=== All examples finished. main() exiting. ===\n");
    return 0;
}