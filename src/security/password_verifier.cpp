#include <quantum/security/password_verifier.hpp>
#include <crypt.h>

bool quantum::security::PasswordVerifier::verify(const std::string& password,
                                                 const std::string& hash,
                                                 const HashAlgorithm& algo) {
    if (password.empty() || hash.empty())
        return false;
    switch (algo)
    {
    case HashAlgorithm::Crypt:
        {
            crypt_data data{};
            char* encrypted = crypt_r(password.c_str(), hash.c_str(), &data);
            return encrypted && std::string(encrypted) == hash;
        }
    default:
        return false;
    }
}