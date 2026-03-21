#include <quantum/security/password_verifier.hpp>
#include <crypt.h>

bool quantum::security::PasswordVerifier::verify(const std::string& password,
                                                 const std::string& hash,
                                                 const HashAlgorithm& algo) {
    if (password.empty() || hash.empty())
        return false;

    switch (algo)
    {
    case HashAlgorithm::Bcrypt:
    case HashAlgorithm::Crypt:
        {
            crypt_data data = {};
            const char* encrypted = crypt_r(password.c_str(), hash.c_str(), &data);
            if (!encrypted) {
                return false;
            }
            const std::string result(encrypted);
            return (result == hash);
        }
    default:
        return false;
    }
}