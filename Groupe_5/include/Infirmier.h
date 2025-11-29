#ifndef INFIRMIER_H
#define INFIRMIER_H

#include "Healthcareprof.h"


class Infirmier : public Healthcareprof
{
    public:
        Infirmier();
        virtual ~Infirmier();
        Infirmier(const Infirmier& other);

    protected:

    private:
};

#endif // INFIRMIER_H
