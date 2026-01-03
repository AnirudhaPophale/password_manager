#ifndef CREDENTIALSERVICE_H
#define CREDENTIALSERVICE_H

#include <QString>

struct CredentialResult
{
    bool found = false;
    int userId = -1;
    QString site;
    QString username;
    QString password;
};

class CredentialService
{
public:
    CredentialResult getCredentialsForSite(int userId, const QString& site);
};

#endif
