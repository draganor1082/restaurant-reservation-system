#pragma once

#include "Table.hpp"

class VIPTable : public Table
{
   private:
    double _extraFee;

    friend class Database;

    VIPTable(unsigned int id, unsigned int capacity, double extraFee, bool status = true);

   public:
    VIPTable(unsigned int capacity, double extraFee, bool status = true);

    double GetExtraFee() const { return _extraFee; }
    void SetEctraFee(double amount);

    bool IsVip() const override { return true; }
};
