#ifndef MEDECIN_H
#define MEDECIN_H

#include "Healthcareprof.h"


class Medecin : public Healthcareprof
{
    public:
        Medecin();
        virtual ~Medecin();
        Medecin(const Medecin& other);

    protected:

    private:
};

#endif // MEDECIN_H
