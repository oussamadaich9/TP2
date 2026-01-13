#ifndef CLIENT_H
#define CLIENT_H

#include <string>
#include <iostream>

class Client {
private:
    std::string identifiant_;
    std::string nom_;
    std::string prenom_;
    bool valide_;

public:
    Client();
    Client(const std::string& identifiant, const std::string& nom, const std::string& prenom);

    bool estValide() const;

    const std::string& identifiant() const;
    const std::string& nom() const;
    const std::string& prenom() const;

    friend std::ostream& operator<<(std::ostream& os, const Client& c);
};

#endif
