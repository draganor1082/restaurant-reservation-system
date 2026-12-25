#include "Models/Reservation.hpp"

Reservation::Reservation(unsigned int customerId, unsigned int tableId, unsigned int guestCount, const Date& date,
                         const Time& startTime, const Time& endTime, ReservationStatus status)
    : _customerId(customerId),
      _tableId(tableId),
      _date(date),
      _startTime(startTime),
      _endTime(endTime),
      _status(status),
      _guestCount(guestCount)
{
    if (startTime >= endTime)
        throw std::invalid_argument("End time must be later than start time");
    else if (customerId == 0 || tableId == 0)
        throw std::invalid_argument("Invalid arguments");
    else if (guestCount == 0)
        throw std::invalid_argument("Guest count must be greater than zero");
    _id = ++_nextID;
}

Reservation::Reservation(unsigned int id, unsigned int customerId, unsigned int tableId, unsigned int guestCount,
                         const Date& date, const Time& startTime, const Time& endTime, ReservationStatus status)
    : _id(id),
      _customerId(customerId),
      _tableId(tableId),
      _date(date),
      _startTime(startTime),
      _endTime(endTime),
      _status(status),
      _guestCount(guestCount)
{
    if (id >= _nextID)
        _nextID = id + 1;

    if (startTime >= endTime)
        throw std::invalid_argument("End time must be later than start time");
    else if (customerId == 0 || tableId == 0)
        throw std::invalid_argument("Invalid arguments");
    else if (guestCount == 0)
        throw std::invalid_argument("Guest count must be greater than zero");
    _id = ++_nextID;
}

void Reservation::SetTime(const Time& startTime, const Time& endTime)
{
    if (startTime >= endTime)
        throw std::invalid_argument("End time must be later than start time");
    else
    {
        _startTime = startTime;
        _endTime = endTime;
    }
}

void Reservation::SetCustomerId(unsigned int customerId)
{
    if (customerId == 0)
        throw std::invalid_argument("Customer id can not equal to 0");
    _customerId = customerId;
}

void Reservation::SetTableId(unsigned int tableId)
{
    if (tableId == 0)
        throw std::invalid_argument("Table id can not equal to 0");
    _tableId = tableId;
}

void Reservation::SetGuestCount(unsigned int guestCount)
{
    if (guestCount == 0)
        throw std::invalid_argument("Guest count must be greater than zero");
    _guestCount = guestCount;
}

bool Reservation::OverlapsWith(const Reservation& other) const
{
    if (_date != other.GetDate())
        return false;
    if (other.GetStatus() == ReservationStatus::Cancelled || _status == ReservationStatus::Cancelled)
        return false;

    return _startTime < other.GetEndTime() && other.GetStartTime() < _endTime;
}

bool Reservation::OverlapsWith(const Reservation& r1, const Reservation& r2) { return r1.OverlapsWith(r2); }

unsigned int Reservation::GetDuration() const
{
    unsigned int start = _startTime.GetMinutes();
    unsigned int end = _endTime.GetMinutes();
    return end - start;
}

unsigned int Reservation::GetDuration(const Reservation& other) { return other.GetDuration(); }

std::ostream& operator<<(std::ostream& out, const Reservation& r)
{
    std::string status = "";
    switch (r.GetStatus())
    {
        case ReservationStatus::Confirmed:
            status = "Confirmed";
            break;
        case ReservationStatus::Completed:
            status = "Completed";
            break;
        case ReservationStatus::Cancelled:
            status = "Cancelled";
            break;
    }

    out << "Reservation #" << r.GetId() << " [" << status << "]\n";
    out << r.GetDate() << " | " << r.GetStartTime() << " - " << r.GetEndTime() << std::endl;
    out << "Table #" << r.GetTableId() << " | Customer #" << r.GetCustomerId() << " | " << r.GetDuration() << " min";

    return out;
}
