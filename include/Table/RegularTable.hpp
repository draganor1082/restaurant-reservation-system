#include "Table.hpp"
#pragma once

class RegularTable : public Table
{
   private:
    friend class Database;

    RegularTable(unsigned int id, unsigned int capacity, bool status = true);

   public:
    RegularTable(unsigned int capacity, bool status = true);

    bool IsVip() const override { return false; }
};
