#pragma once
#include <string>

namespace quantum::security
{
    enum class HashAlgorithm {
        Crypt,
        Bcrypt,
        Argon2
    };

    class PasswordVerifier
    {
    public:
        static bool verify(const std::string& password,
                           const std::string& hash,
                           const HashAlgorithm& algo);

    private:
        PasswordVerifier() = default;
    };
}