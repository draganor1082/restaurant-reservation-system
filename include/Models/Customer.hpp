#pragma once

class Customer
{
   private:
    unsigned int _id;
    std::string _name;
    std::string _phoneNumber;
    bool _isVIP = false;

    inline static unsigned int _totalNumberOfCustomers = 0;

    friend class Database;

    Customer(unsigned int id, const std::string& name, const std::string& phoneNumber, const bool isVip = false)
        : _id(id), _name(name), _phoneNumber(phoneNumber), _isVIP(isVip)
    {
        if (id > _totalNumberOfCustomers)
            _totalNumberOfCustomers = id;
    }

   public:
    Customer(const std::string& name, const std::string& phoneNumber, const bool isVip = false)
        : _name(name), _phoneNumber(phoneNumber), _isVIP(isVip)
    {
        _id = ++_totalNumberOfCustomers;
    }

    unsigned int GetId() const { return _id; }
    const std::string& GetName() const { return _name; }
    const std::string& GetPhone() const { return _phoneNumber; }

    bool IsVIP() const { return _isVIP; }

    void SetVIP(bool status) { _isVIP = status; }
    void SetPhoneNumber(const std::string& newPhoneNumber);  // TBD

    Customer& operator=(const Customer& other) = delete;
    Customer(const Customer& other) = default;
};
