# ATTENTION

- The behavior of the MSVC compiler is very strange. Its std::is_convertible<> behavior does not fully conform to the C++ standard. Specifically, MSVC allows "functions" to be implicitly converted to "void*", "const void*", and "void* const" types, which contradicts the C++ standard.


