#include "Database/Database.hpp"

Database::Database(const std::string& dbPath) : _db(dbPath, SQLite::OPEN_CREATE | SQLite::OPEN_READWRITE)
{
    _db.exec("PRAGMA foreign_keys = ON;");
}

bool Database::InitSchema(const std::string& schemaPath)
{
    FILE* file = std::fopen(schemaPath.c_str(), "rb");
    if (!file)
        return false;

    std::string sql;
    char buffer[4096];
    std::size_t bytesRead = 0;

    while ((bytesRead = fread(buffer, 1, sizeof(buffer), file)) > 0)
    {
        sql.append(buffer, bytesRead);
    }

    std::fclose(file);

    try
    {
        _db.exec(sql);
        return true;
    }
    catch (const SQLite::Exception& ex)
    {
        std::cerr << "InitSchema error: " << ex.what() << std::endl;
        return false;
    }
}

bool Database::InsertCustomer(const Customer& customer)
{
    try
    {
        SQLite::Statement query(_db, "INSERT INTO customers (id, name, phone, is_vip) VALUES (?, ?, ?, ?);");
        query.bind(1, customer.GetId());
        query.bind(2, customer.GetName());
        query.bind(3, customer.GetPhone());
        query.bind(4, customer.IsVIP() ? 1 : 0);
        query.exec();
        return true;
    }
    catch (const SQLite::Exception& ex)
    {
        std::cerr << "InsertCustomer error: " << ex.what() << std::endl;
        return false;
    }
}

bool Database::DeleteCustomer(const unsigned int id)
{
    try
    {
        SQLite::Statement query(_db, "DELETE FROM customers WHERE id = ?;");
        query.bind(1, id);
        return query.exec() > 0;
    }
    catch (const SQLite::Exception& ex)
    {
        std::cerr << "DeleteCustomer error: " << ex.what() << std::endl;
        return false;
    }
}

std::unordered_map<unsigned int, Customer> Database::LoadCustomers()
{
    std::unordered_map<unsigned int, Customer> customers;
    try
    {
        SQLite::Statement query(_db, "SELECT id, name, phone, is_vip FROM customers;");

        while (query.executeStep())
        {
            unsigned int id = static_cast<unsigned int>(query.getColumn(0).getInt());
            std::string name = query.getColumn(1).getString();
            std::string phone = query.getColumn(2).getString();
            bool isVip = query.getColumn(3).getInt() != 0;

            customers.emplace(id, Customer(id, name, phone, isVip));
        }
    }
    catch (const SQLite::Exception& ex)
    {
        std::cerr << "LoadCustomers error: " << ex.what() << std::endl;
    }
    return customers;
}

bool Database::InsertTable(const Table& table)
{
    try
    {
        SQLite::Statement query(
            _db, "INSERT INTO tables (id, capacity, is_active, is_vip, vip_fee) VALUES (?, ?, ?, ?, ?);");

        query.bind(1, table.GetId());
        query.bind(2, table.GetCapacity());
        query.bind(3, table.IsActive() ? 1 : 0);
        query.bind(4, table.IsVip() ? 1 : 0);

        double vipFee = 0.0;
        if (const auto* vipTable = dynamic_cast<const VIPTable*>(&table))
        {
            vipFee = vipTable->GetExtraFee();
        }

        query.bind(5, vipFee);

        query.exec();
        return true;
    }
    catch (const SQLite::Exception& ex)
    {
        std::cerr << "InsertTable error: " << ex.what() << std::endl;
        return false;
    }
}

bool Database::DeleteTable(const unsigned int id)
{
    try
    {
        SQLite::Statement query(_db, "DELETE FROM tables WHERE id = ?;");
        query.bind(1, id);
        return query.exec() > 0;
    }
    catch (const SQLite::Exception& ex)
    {
        std::cerr << "DeleteTable error: " << ex.what() << std::endl;
        return false;
    }
}

std::vector<std::unique_ptr<Table>> Database::LoadTables()
{
    std::vector<std::unique_ptr<Table>> tables;

    try
    {
        SQLite::Statement query(_db, "SELECT id, capacity, is_active, is_vip, vip_fee FROM tables;");

        while (query.executeStep())
        {
            unsigned int id = query.getColumn(0).getInt();
            unsigned int capacity = query.getColumn(1).getInt();
            bool is_active = query.getColumn(2).getInt() != 0;
            bool is_vip = query.getColumn(3).getInt() != 0;
            double vip_fee = query.getColumn(4).getDouble();

            if (is_vip)
                tables.push_back(std::unique_ptr<Table>(new VIPTable(id, capacity, vip_fee, is_active)));
            else
                tables.push_back(std::unique_ptr<Table>(new RegularTable(id, capacity, is_active)));
        }
    }
    catch (const SQLite::Exception& ex)
    {
        std::cerr << "LoadTables error: " << ex.what() << std::endl;
    }

    return tables;
}

bool Database::InsertReservation(const Reservation& reservation)
{
    try
    {
        SQLite::Statement query(
            _db,
            "INSERT INTO reservations (id, customer_id, table_id, guest_count, date, start_min, end_min, status) "
            "VALUES (?, ?, ?, ?, ?, ?, ?, ?);");

        query.bind(1, reservation.GetId());
        query.bind(2, reservation.GetCustomerId());
        query.bind(3, reservation.GetTableId());
        query.bind(4, reservation.GetGuestCount());

        const Date& d = reservation.GetDate();
        std::string dateStr = std::format("{:04}-{:02}-{:02}", d.GetYear(), d.GetMonth(), d.GetDay());
        query.bind(5, dateStr);

        query.bind(6, reservation.GetStartTime().ToMinutes());
        query.bind(7, reservation.GetEndTime().ToMinutes());

        std::string status;

        switch (reservation.GetStatus())
        {
            case ReservationStatus::Confirmed:
                status = "Confirmed";
                break;
            case ReservationStatus::Cancelled:
                status = "Cancelled";
                break;
            case ReservationStatus::Completed:
                status = "Completed";
                break;
        }

        query.bind(8, status);

        return query.exec() > 0;
    }
    catch (const SQLite::Exception& ex)
    {
        std::cerr << "InsertReservation error: " << ex.what() << std::endl;
        return false;
    }
}

bool Database::DeleteReservation(unsigned int id)
{
    try
    {
        SQLite::Statement query(_db, "DELETE FROM reservations WHERE id = ?;");
        query.bind(1, id);
        return query.exec() > 0;
    }
    catch (const SQLite::Exception& ex)
    {
        std::cerr << "DeleteReservation error: " << ex.what() << std::endl;
        return false;
    }
}

bool Database::UpdateReservation(const Reservation& reservation)
{
    try
    {
        SQLite::Statement query(_db,
                                "UPDATE reservations "
                                "SET customer_id = ?, table_id = ?, guest_count = ?, "
                                "date = ?, start_min = ?, end_min = ?, status = ? WHERE id = ?;");

        query.bind(1, reservation.GetCustomerId());
        query.bind(2, reservation.GetTableId());
        query.bind(3, reservation.GetGuestCount());

        const Date& d = reservation.GetDate();
        std::string dateStr = std::format("{:04}-{:02}-{:02}", d.GetYear(), d.GetMonth(), d.GetDay());
        query.bind(4, dateStr);

        query.bind(5, reservation.GetStartTime().ToMinutes());
        query.bind(6, reservation.GetEndTime().ToMinutes());

        std::string status;

        switch (reservation.GetStatus())
        {
            case ReservationStatus::Confirmed:
                status = "Confirmed";
                break;
            case ReservationStatus::Cancelled:
                status = "Cancelled";
                break;
            case ReservationStatus::Completed:
                status = "Completed";
                break;
        }

        query.bind(7, status);

        query.bind(8, reservation.GetId());

        return query.exec() > 0;
    }
    catch (const SQLite::Exception& ex)
    {
        std::cerr << "UpdateReservation error: " << ex.what() << std::endl;
        return false;
    }
}

std::vector<std::unique_ptr<Reservation>> Database::LoadReservations()
{
    std::vector<std::unique_ptr<Reservation>> reservations;

    try
    {
        SQLite::Statement query(
            _db, "SELECT id, customer_id, table_id, guest_count, date, start_min, end_min, status FROM reservations;");

        while (query.executeStep())
        {
            unsigned int id = query.getColumn(0).getInt();
            unsigned int customer_id = query.getColumn(1).getInt();
            unsigned int table_id = query.getColumn(2).getInt();
            unsigned int guest_count = query.getColumn(3).getInt();
            std::string date = query.getColumn(4).getString();
            unsigned int start_min = query.getColumn(5).getInt();
            unsigned int end_min = query.getColumn(6).getInt();
            std::string statusStr = query.getColumn(7).getString();

            ReservationStatus status;

            if (statusStr == "Confirmed")
                status = ReservationStatus::Confirmed;
            else if (statusStr == "Cancelled")
                status = ReservationStatus::Cancelled;
            else
                status = ReservationStatus::Completed;

            Time start = Time::FromMinutes(start_min);
            Time end = Time::FromMinutes(end_min);

            int year = std::stoi(date.substr(0, 4));
            int month = std::stoi(date.substr(5, 2));
            int day = std::stoi(date.substr(8, 2));
            Date reservationDate(day, month, year);

            reservations.push_back(std::unique_ptr<Reservation>(
                new Reservation(id, customer_id, table_id, guest_count, reservationDate, start, end, status)));
        }
    }
    catch (const SQLite::Exception& ex)
    {
        std::cerr << "LoadReservations error: " << ex.what() << std::endl;
    }

    return reservations;
}
