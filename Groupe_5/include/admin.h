#ifndef ADMIN_H
#define ADMIN_H
#include "../include/user.h"


class admin : public user
{
    public:
    //constructors
        admin();
        admin(string nom, string prenom, string role="admin", string email="", string telephone="");
        admin(const admin& other);
        //destructor
        ~admin();

        //others methods
        user creer_compte();
        bool supprimer_compte(long user_id);
        bool modifier_role(long user_id, string new_role);


    protected:

    private:
};

#endif // ADMIN_H
