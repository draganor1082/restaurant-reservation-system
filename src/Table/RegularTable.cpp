#include "Table/RegularTable.hpp"

RegularTable::RegularTable(unsigned int capacity, bool status) : Table(capacity, status) {}

RegularTable::RegularTable(unsigned int id, unsigned int capacity, bool status) : Table(id, capacity, status) {}
