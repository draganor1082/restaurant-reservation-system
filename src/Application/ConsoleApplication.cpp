#include "Application/ConsoleApplication.hpp"

void ConsoleApplication::RunMainMenu()
{
    while (true)
    {
        ClearScreen();
        ShowMainMenu();

        std::string choice;

        if (!std::getline(std::cin, choice))
            break;

        if (choice == "1")
            RunCustomersMenu();
        else if (choice == "2")
            RunTablesMenu();
        else if (choice == "3")
            RunReservationsMenu();
        else if (choice == "0")
            break;
        else
        {
            std::cout << "\nInvalid option. Please try again.\n";
            Pause();
        }
    }
}

void ConsoleApplication::ShowMainMenu() const
{
    std::cout << "==================================================\n";
    std::cout << "          RESTAURANT RESERVATION SYSTEM\n";
    std::cout << "==================================================\n\n";

    std::cout << "                    MAIN MENU\n\n";

    std::cout << "             1. Customer Management\n";
    std::cout << "             2. Table Management\n";
    std::cout << "             3. Reservation Management\n\n";

    std::cout << "             0. Exit\n\n";

    std::cout << "--------------------------------------------------\n";
    std::cout << "Select an option: ";
}

void ConsoleApplication::ShowCustomersMenu() const
{
    std::cout << "==================================================\n";
    std::cout << "                CUSTOMER MANAGEMENT\n";
    std::cout << "==================================================\n\n";

    std::cout << "    1. Find Customer by ID\n";
    std::cout << "    2. Add New Customer\n";
    std::cout << "    3. View Customer Reservations\n";
    std::cout << "    4. Delete Customer\n\n";

    std::cout << "    0. Back to Main Menu\n\n";

    std::cout << "--------------------------------------------------\n";
    std::cout << "Select an option: ";
}

void ConsoleApplication::RunCustomersMenu()
{
    while (true)
    {
        ClearScreen();
        ShowCustomersMenu();

        std::string choice;

        if (!std::getline(std::cin, choice))
            return;

        if (choice == "1")
            FindCustomerById();
        else if (choice == "2")
            AddNewCustomer();
        else if (choice == "3")
            ViewCustomerReservations();
        else if (choice == "4")
            DeleteCustomer();
        else if (choice == "0")
            return;
        else
        {
            std::cout << "\nInvalid option. Please try again.\n";
            Pause();
        }
    }
}

void ConsoleApplication::FindCustomerById()
{
    ClearScreen();

    std::cout << "========== FIND CUSTOMER ==========\n\n";

    unsigned int customerId;

    if (!ReadUnsignedInt("Enter customer ID: ", customerId))
        return;

    const Customer* customer = _reservationService.GetCustomer(customerId);

    if (customer == nullptr)
    {
        std::cout << "\nCustomer not found.\n";
    }
    else
    {
        std::cout << "\nCustomer found:\n\n";
        PrintCustomer(*customer);
    }

    Pause();
}

void ConsoleApplication::AddNewCustomer()
{
    ClearScreen();

    std::cout << "========== ADD NEW CUSTOMER ==========\n\n";

    std::string name;
    std::string phone;

    std::cout << "Enter customer name: ";

    if (!std::getline(std::cin, name))
        return;

    std::cout << "Enter phone number: ";

    if (!std::getline(std::cin, phone))
        return;

    if (name.find_first_not_of(" \t") == std::string::npos || phone.find_first_not_of(" \t") == std::string::npos)
    {
        std::cout << "\nName and phone number cannot be empty.\n";
        Pause();
        return;
    }

    bool isVIP = ConfirmAction("Is this a VIP customer?");

    Customer customer(name, phone, isVIP);

    unsigned int customerId = customer.GetId();

    if (_reservationService.AddCustomer(customer))
    {
        std::cout << "\nCustomer successfully added!\n";
        std::cout << "Assigned ID: " << customerId << '\n';
    }
    else
    {
        std::cout << "\nFailed to add customer.\n";
    }

    Pause();
}

void ConsoleApplication::ViewCustomerReservations()
{
    ClearScreen();

    std::cout << "========== CUSTOMER RESERVATIONS ==========\n\n";

    unsigned int customerId;

    if (!ReadUnsignedInt("Ebter customer ID: ", customerId))
    {
        return;
    }

    const Customer* customer = _reservationService.GetCustomer(customerId);

    if (customer == nullptr)
    {
        std::cout << "\nCustomer not found.\n";
        Pause();
        return;
    }

    std::cout << "\nReservations for ";
    std::cout << customer->GetName() << " (ID: " << customerId << ")\n\n";

    const auto history = _reservationService.GetCustomerHistory(customerId);

    PrintReservations(history);
    Pause();
}

void ConsoleApplication::DeleteCustomer()
{
    ClearScreen();

    std::cout << "========== DELETE CUSTOMER ==========\n\n";

    unsigned int customerId;

    if (!ReadUnsignedInt("Enter customer ID: ", customerId))
        return;

    const Customer* customer = _reservationService.GetCustomer(customerId);

    if (customer == nullptr)
    {
        std::cout << "\nCustomer not found.\n";
        Pause();
        return;
    }

    if (!ConfirmAction("Are you sure you want to delete this customer?"))
    {
        std::cout << "\nOperation cancelled.\n";
        Pause();
        return;
    }

    if (_reservationService.DeleteCustomer(customerId))
    {
        std::cout << "\nCustomer successfully deleted.\n";
    }
    else
    {
        std::cout << "\nFailed to delete customer.\n";
    }

    Pause();
}

void ConsoleApplication::RunTablesMenu()
{
    while (true)
    {
        ClearScreen();
        ShowTablesMenu();

        std::string choice;

        if (!std::getline(std::cin, choice))
            return;

        if (choice == "1")
            FindTableById();
        else if (choice == "2")
            AddRegularTable();
        else if (choice == "3")
            AddVIPTable();
        else if (choice == "4")
            ViewTableSchedule();
        else if (choice == "5")
            ViewAvailableTimeSlots();
        else if (choice == "6")
            DeleteTable();
        else if (choice == "0")
            return;
        else
        {
            std::cout << "\nInvalid option. Please try again.\n";
            Pause();
        }
    }
}

void ConsoleApplication::FindTableById()
{
    ClearScreen();
    std::cout << "========== FIND TABLE ==========\n\n";

    unsigned int tableId;

    if (!ReadUnsignedInt("Enter table ID: ", tableId))
    {
        return;
    }

    const Table* table = _reservationService.GetTable(tableId);

    if (table == nullptr)
    {
        std::cout << "\nTable not found.\n";
    }
    else
    {
        std::cout << "\nTable found\n";
        PrintTable(*table);
    }

    Pause();
}

void ConsoleApplication::AddRegularTable()
{
    ClearScreen();
    std::cout << "========== ADD REGULAR TABLE ==========\n\n";

    unsigned int capacity;

    if (!ReadUnsignedInt("Enter table capacity: ", capacity))
        return;

    auto table = std::make_unique<RegularTable>(capacity);
    const unsigned int tableId = table->GetId();

    if (_reservationService.AddTable(std::move(table)))
    {
        std::cout << "\nRegular table successfully added.\n";
        std::cout << "Assigned ID: " << tableId << '\n';
    }
    else
    {
        std::cout << "\nFailed to add table.\n";
    }

    Pause();
}

void ConsoleApplication::AddVIPTable()
{
    ClearScreen();
    std::cout << "========== ADD VIP TABLE ==========\n\n";

    unsigned int capacity;

    if (!ReadUnsignedInt("Enter table capacity: ", capacity))
        return;

    auto table = std::make_unique<VIPTable>(capacity, 0);
    const unsigned int tableId = table->GetId();

    if (_reservationService.AddTable(std::move(table)))
    {
        std::cout << "\nVIP table successfully added.\n";
        std::cout << "Assigned ID: " << tableId << '\n';
    }
    else
    {
        std::cout << "\nFailed to add table.\n";
    }

    Pause();
}

void ConsoleApplication::ViewTableSchedule()
{
    ClearScreen();

    std::cout << "========== TABLE SCHEDULE ==========\n\n";

    unsigned int tableId;

    if (!ReadUnsignedInt("Enter table ID: ", tableId))
        return;

    const Table* table = _reservationService.GetTable(tableId);

    if (table == nullptr)
    {
        std::cout << "\nTable not found.\n";
        Pause();
        return;
    }

    auto date = ReadDate("Enter date (DD.MM.YYYY): ");

    if (date == std::nullopt)
        return;

    auto reservationsId = _reservationService.GetTableReservationsOnDate(tableId, *date);

    std::cout << "\nSchedule for table #" << table->GetId() << " on " << *date << ":\n\n";

    PrintReservations(reservationsId);

    Pause();
}

void ConsoleApplication::ViewAvailableTimeSlots()
{
    ClearScreen();

    std::cout << "========== AVAILABLE TIME SLOTS ==========\n\n";

    unsigned int tableId;

    if (!ReadUnsignedInt("Enter table ID: ", tableId))
        return;

    const Table* table = _reservationService.GetTable(tableId);

    if (table == nullptr)
    {
        std::cout << "\nTable not found.\n";
        Pause();
        return;
    }

    auto date = ReadDate("Enter date (DD.MM.YYYY): ");

    if (!date.has_value())
        return;

    const auto intervals = _reservationService.FindFreeIntervals(tableId, *date);

    std::cout << "\nAvailable intervals for table #" << tableId << " on " << *date << ":\n\n";

    if (intervals.empty())
    {
        std::cout << "No available time slots.\n";
    }
    else
    {
        for (const TimeInterval& interval : intervals)
        {
            std::cout << interval.start << " - " << interval.end << '\n';
        }
    }

    Pause();
}

void ConsoleApplication::DeleteTable()
{
    ClearScreen();

    std::cout << "========== DELETE TABLE ==========\n\n";

    unsigned int tableId;

    if (!ReadUnsignedInt("Enter table ID: ", tableId))
        return;

    const Table* table = _reservationService.GetTable(tableId);

    if (table == nullptr)
    {
        std::cout << "\nTable not found.\n";
        Pause();
        return;
    }

    if (!ConfirmAction("Are you sure you want to delete this table?"))
    {
        std::cout << "\nOperation cancelled.\n";
        Pause();
        return;
    }

    if (_reservationService.DeleteTable(tableId))
    {
        std::cout << "\nTable successfully deleted.\n";
    }
    else
    {
        std::cout << "\nFailed to delete table.\n";
    }

    Pause();
}

void ConsoleApplication::ShowTablesMenu() const
{
    std::cout << "==================================================\n";
    std::cout << "                  TABLE MANAGEMENT\n";
    std::cout << "==================================================\n\n";

    std::cout << "    1. Find Table by ID\n";
    std::cout << "    2. Add Regular Table\n";
    std::cout << "    3. Add VIP Table\n";
    std::cout << "    4. View Table Schedule\n";
    std::cout << "    5. View Available Time Slots\n";
    std::cout << "    6. Delete Table\n\n";

    std::cout << "    0. Back to Main Menu\n\n";

    std::cout << "--------------------------------------------------\n";
    std::cout << "Select an option: ";
}

void ConsoleApplication::RunReservationsMenu()
{
    while (true)
    {
        ClearScreen();
        ShowReservationsMenu();

        std::string choice;

        if (!std::getline(std::cin, choice))
            return;

        if (choice == "1")
            FindReservationById();
        else if (choice == "2")
            SearchReservationsByCustomer();
        else if (choice == "3")
            SearchReservationsByTable();
        else if (choice == "4")
            CreateReservation();
        else if (choice == "5")
            CreateReservationAutomatically();
        else if (choice == "6")
            FindAlternativeReservationTime();
        else if (choice == "7")
            RunModifyReservationMenu();
        else if (choice == "8")
            CancelReservation();
        else if (choice == "9")
            DeleteReservation();
        else if (choice == "0")
            return;
        else
        {
            std::cout << "\nInvalid option. Please try again.\n";
            Pause();
        }
    }
}

void ConsoleApplication::FindReservationById()
{
    ClearScreen();

    std::cout << "========== FIND RESERVATION ==========\n\n";

    unsigned int reservationId;

    if (!ReadUnsignedInt("Enter reservation ID: ", reservationId))
        return;

    const Reservation* reservation = _reservationService.GetReservation(reservationId);

    if (reservation == nullptr)
    {
        std::cout << "\nReservation not found.\n";
    }
    else
    {
        std::cout << "\nReservation found:\n\n";
        PrintReservation(*reservation);
    }

    Pause();
}

void ConsoleApplication::SearchReservationsByCustomer()
{
    ClearScreen();

    std::cout << "========== SEARCH BY CUSTOMER ==========\n\n";

    unsigned int customerId;

    if (!ReadUnsignedInt("Enter customer ID: ", customerId))
        return;

    const Customer* customer = _reservationService.GetCustomer(customerId);

    if (customer == nullptr)
    {
        std::cout << "\nCustomer not found.\n";
        Pause();
        return;
    }

    std::cout << "\nReservations for " << customer->GetName() << " (ID: " << customerId << "):\n\n";

    const auto history = _reservationService.GetCustomerHistory(customerId);

    PrintReservations(history);
    Pause();
}

void ConsoleApplication::SearchReservationsByTable()
{
    ClearScreen();

    std::cout << "========== SEARCH BY TABLE ==========\n\n";

    unsigned int tableId;

    if (!ReadUnsignedInt("Enter table ID: ", tableId))
        return;

    const Table* table = _reservationService.GetTable(tableId);

    if (table == nullptr)
    {
        std::cout << "\nTable not found.\n";
        Pause();
        return;
    }

    std::cout << "\nReservations for table #" << tableId << ":\n\n";

    const auto history = _reservationService.GetTableHistory(tableId);

    PrintReservations(history);
    Pause();
}

void ConsoleApplication::CreateReservation()
{
    ClearScreen();

    std::cout << "========== CREATE RESERVATION ==========\n\n";

    unsigned int customerId;
    unsigned int tableId;
    unsigned int guestCount;

    if (!ReadUnsignedInt("Customer ID: ", customerId))
        return;

    if (!ReadUnsignedInt("Table ID: ", tableId))
        return;

    if (!ReadUnsignedInt("Number of guests: ", guestCount))
        return;

    auto date = ReadDate("Date (DD.MM.YYYY): ");
    if (!date.has_value())
        return;

    auto startTime = ReadTime("Start time (HH:MM): ");
    if (!startTime.has_value())
        return;

    auto endTime = ReadTime("End time (HH:MM): ");
    if (!endTime.has_value())
        return;

    if (!(*startTime < *endTime))
    {
        std::cout << "\nEnd time must be later than start time.\n";
        Pause();
        return;
    }

    auto result = _reservationService.CreateReservation(customerId, tableId, guestCount, *date, *startTime, *endTime);

    if (!result.has_value())
    {
        std::cout << "\nReservation could not be created.\n";
        std::cout << "Check customer, table, VIP restrictions, capacity "
                     "and table availability.\n";
    }
    else
    {
        std::cout << "\nReservation successfully created!\n";
        std::cout << "Reservation ID: " << *result << '\n';
    }

    Pause();
}

void ConsoleApplication::CreateReservationAutomatically()
{
    ClearScreen();

    std::cout << "========== AUTOMATIC RESERVATION ==========\n\n";

    unsigned int customerId;
    unsigned int guestCount;

    if (!ReadUnsignedInt("Customer ID: ", customerId))
        return;

    if (!ReadUnsignedInt("Number of guests: ", guestCount))
        return;

    auto date = ReadDate("Date (DD.MM.YYYY): ");
    if (!date.has_value())
        return;

    auto startTime = ReadTime("Start time (HH:MM): ");
    if (!startTime.has_value())
        return;

    auto endTime = ReadTime("End time (HH:MM): ");
    if (!endTime.has_value())
        return;

    if (!(*startTime < *endTime))
    {
        std::cout << "\nEnd time must be later than start time.\n";
        Pause();
        return;
    }

    auto result = _reservationService.CreateReservationAuto(customerId, guestCount, *date, *startTime, *endTime);

    if (!result.has_value())
    {
        std::cout << "\nNo suitable table is available for this reservation.\n";
    }
    else
    {
        std::cout << "\nReservation successfully created!\n";
        std::cout << "Automatically selected table and assigned ID: " << *result << '\n';
    }

    Pause();
}

void ConsoleApplication::FindAlternativeReservationTime()
{
    ClearScreen();

    std::cout << "========== FIND ALTERNATIVE RESERVATION TIME ==========\n\n";

    unsigned int customerId;
    unsigned int guestCount;

    if (!ReadUnsignedInt("Customer ID: ", customerId))
        return;

    if (!ReadUnsignedInt("Number of guests: ", guestCount))
        return;

    auto date = ReadDate("Requested date (DD.MM.YYYY): ");
    if (!date.has_value())
        return;

    auto startTime = ReadTime("Requested start time (HH:MM): ");
    if (!startTime.has_value())
        return;

    auto endTime = ReadTime("Requested end time (HH:MM): ");
    if (!endTime.has_value())
        return;

    if (!(*startTime < *endTime))
    {
        std::cout << "\nEnd time must be later than start time.\n";
        Pause();
        return;
    }

    const auto suggestion =
        _reservationService.FindBestReservation(customerId, guestCount, *date, *startTime, *endTime);

    if (!suggestion.has_value())
    {
        std::cout << "\nNo suitable reservation time was found.\n";
        Pause();
        return;
    }

    std::cout << "\nSuggested reservation:\n";
    std::cout << "Table ID: " << suggestion->tableId << '\n';
    std::cout << "Date: " << suggestion->date << '\n';
    std::cout << "Time: " << suggestion->startTime << " - " << suggestion->endTime << '\n';

    std::cout << "\nThe suggestion has not been booked yet.\n";

    if (!ConfirmAction("Would you like to create this reservation?"))
    {
        std::cout << "\nSuggestion declined.\n";
        Pause();
        return;
    }

    auto result = _reservationService.CreateReservation(customerId, suggestion->tableId, guestCount, suggestion->date,
                                                        suggestion->startTime, suggestion->endTime);

    if (!result.has_value())
    {
        std::cout << "\nFailed to create the suggested reservation.\n";
    }
    else
    {
        std::cout << "\nReservation successfully created!\n";
        std::cout << "Reservation ID: " << *result << '\n';
    }

    Pause();
}

void ConsoleApplication::ModifyReservationDateTime(unsigned int reservationId)
{
    ClearScreen();

    std::cout << "========== CHANGE DATE AND TIME ==========\n\n";

    auto date = ReadDate("New date (DD.MM.YYYY): ");
    if (!date.has_value())
        return;

    auto startTime = ReadTime("New start time (HH:MM): ");
    if (!startTime.has_value())
        return;

    auto endTime = ReadTime("New end time (HH:MM): ");
    if (!endTime.has_value())
        return;

    if (!(*startTime < *endTime))
    {
        std::cout << "\nEnd time must be later than start time.\n";
        Pause();
        return;
    }

    if (_reservationService.ChangeReservationTime(reservationId, *date, *startTime, *endTime))
    {
        std::cout << "\nReservation date and time successfully changed.\n";
    }
    else
    {
        std::cout << "\nFailed to change reservation date and time.\n";
        std::cout << "The requested time may be unavailable.\n";
    }

    Pause();
}

void ConsoleApplication::ModifyReservationCustomer(unsigned int reservationId)
{
    ClearScreen();

    std::cout << "========== CHANGE RESERVATION CUSTOMER ==========\n\n";

    unsigned int customerId;

    if (!ReadUnsignedInt("New customer ID: ", customerId))
        return;

    if (_reservationService.ChangeReservationCustomer(reservationId, customerId))
    {
        std::cout << "\nReservation customer successfully changed.\n";
    }
    else
    {
        std::cout << "\nFailed to change reservation customer.\n";
        std::cout << "Check whether the customer exists and is eligible "
                     "for the assigned table.\n";
    }

    Pause();
}

void ConsoleApplication::ModifyReservationTable(unsigned int reservationId)
{
    ClearScreen();

    std::cout << "========== CHANGE RESERVATION TABLE ==========\n\n";

    unsigned int tableId;

    if (!ReadUnsignedInt("New table ID: ", tableId))
        return;

    if (_reservationService.ChangeReservationTable(reservationId, tableId))
    {
        std::cout << "\nReservation table successfully changed.\n";
    }
    else
    {
        std::cout << "\nFailed to change reservation table.\n";
        std::cout << "Check table capacity, availability and VIP restrictions.\n";
    }

    Pause();
}

void ConsoleApplication::ModifyReservationGuestCount(unsigned int reservationId)
{
    ClearScreen();

    std::cout << "========== CHANGE GUEST COUNT ==========\n\n";

    unsigned int guestCount;

    if (!ReadUnsignedInt("New guest count: ", guestCount))
        return;

    if (_reservationService.ChangeReservationGuestCount(reservationId, guestCount))
    {
        std::cout << "\nGuest count successfully changed.\n";
    }
    else
    {
        std::cout << "\nFailed to change guest count.\n";
        std::cout << "The new guest count may exceed the table capacity.\n";
    }

    Pause();
}

void ConsoleApplication::CancelReservation()
{
    ClearScreen();

    std::cout << "========== CANCEL RESERVATION ==========\n\n";

    unsigned int reservationId;

    if (!ReadUnsignedInt("Enter reservation ID: ", reservationId))
        return;

    const Reservation* reservation = _reservationService.GetReservation(reservationId);

    if (reservation == nullptr)
    {
        std::cout << "\nReservation not found.\n";
        Pause();
        return;
    }

    std::cout << '\n';
    PrintReservation(*reservation);

    if (!ConfirmAction("\nAre you sure you want to cancel this reservation?"))
    {
        std::cout << "\nOperation cancelled.\n";
        Pause();
        return;
    }

    if (_reservationService.CancelReservation(reservationId))
    {
        std::cout << "\nReservation successfully cancelled.\n";
    }
    else
    {
        std::cout << "\nFailed to cancel reservation.\n";
        std::cout << "It may already be cancelled or completed.\n";
    }

    Pause();
}

void ConsoleApplication::DeleteReservation()
{
    ClearScreen();

    std::cout << "========== DELETE RESERVATION ==========\n\n";

    unsigned int reservationId;

    if (!ReadUnsignedInt("Enter reservation ID: ", reservationId))
        return;

    const Reservation* reservation = _reservationService.GetReservation(reservationId);

    if (reservation == nullptr)
    {
        std::cout << "\nReservation not found.\n";
        Pause();
        return;
    }

    std::cout << '\n';
    PrintReservation(*reservation);

    if (!ConfirmAction("\nAre you sure you want to permanently delete this reservation?"))
    {
        std::cout << "\nOperation cancelled.\n";
        Pause();
        return;
    }

    if (_reservationService.DeleteReservation(reservationId))
    {
        std::cout << "\nReservation successfully deleted.\n";
    }
    else
    {
        std::cout << "\nFailed to delete reservation.\n";
    }

    Pause();
}

void ConsoleApplication::ShowReservationsMenu() const
{
    std::cout << "==================================================\n";
    std::cout << "               RESERVATION MANAGEMENT\n";
    std::cout << "==================================================\n\n";

    std::cout << "    1. Find Reservation by ID\n";
    std::cout << "    2. Search Reservations by Customer\n";
    std::cout << "    3. Search Reservations by Table\n\n";

    std::cout << "    4. Create Reservation\n";
    std::cout << "    5. Create Reservation Automatically\n";
    std::cout << "    6. Find Alternative Reservation Time\n\n";

    std::cout << "    7. Modify Reservation\n";
    std::cout << "    8. Cancel Reservation\n";
    std::cout << "    9. Delete Reservation\n\n";

    std::cout << "    0. Back to Main Menu\n\n";

    std::cout << "--------------------------------------------------\n";
    std::cout << "Select an option: ";
}

void ConsoleApplication::ShowModifyReservationMenu() const
{
    std::cout << "==================================================\n";
    std::cout << "                MODIFY RESERVATION\n";
    std::cout << "==================================================\n\n";

    std::cout << "    1. Change Date and Time\n";
    std::cout << "    2. Change Customer\n";
    std::cout << "    3. Change Table\n";
    std::cout << "    4. Change Guest Count\n\n";

    std::cout << "    0. Back to Reservations Menu\n\n";

    std::cout << "--------------------------------------------------\n";
    std::cout << "Select an option: ";
}

void ConsoleApplication::RunModifyReservationMenu()
{
    ClearScreen();

    std::cout << "========== MODIFY RESERVATION ==========\n\n";

    unsigned int reservationId;

    if (!ReadUnsignedInt("Enter reservation ID: ", reservationId))
        return;

    const Reservation* reservation = _reservationService.GetReservation(reservationId);

    if (reservation == nullptr)
    {
        std::cout << "\nReservation not found.\n";
        Pause();
        return;
    }

    if (reservation->GetStatus() != ReservationStatus::Confirmed)
    {
        std::cout << "\nOnly confirmed reservations can be modified.\n";
        Pause();
        return;
    }

    while (true)
    {
        ClearScreen();

        std::cout << "Modifying reservation #" << reservationId << "\n\n";
        ShowModifyReservationMenu();

        std::string choice;

        if (!std::getline(std::cin, choice))
            return;

        if (choice == "1")
            ModifyReservationDateTime(reservationId);
        else if (choice == "2")
            ModifyReservationCustomer(reservationId);
        else if (choice == "3")
            ModifyReservationTable(reservationId);
        else if (choice == "4")
            ModifyReservationGuestCount(reservationId);
        else if (choice == "0")
            return;
        else
        {
            std::cout << "\nInvalid option. Please try again.\n";
            Pause();
        }
    }
}

void ConsoleApplication::PrintReservations(const std::vector<unsigned int>& history) const
{
    for (auto reservationId : history)
    {
        const Reservation* reservation = _reservationService.GetReservation(reservationId);

        PrintReservation(*reservation);
    }
}

void ConsoleApplication::ClearScreen() const
{
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}

void ConsoleApplication::Pause() const
{
    std::cout << "\nPress Enter to continue...";

    std::string input;
    std::getline(std::cin, input);
}

void ConsoleApplication::ShowNotImplemented(const std::string& feature) const
{
    std::cout << "\n" << feature << " is not implemented yet.\n";
    Pause();
}

bool ConsoleApplication::ReadUnsignedInt(const std::string& prompt, unsigned int& value) const
{
    std::cout << prompt;

    std::string input;

    if (!std::getline(std::cin, input))
        return false;

    auto [ptr, error] = std::from_chars(input.data(), input.data() + input.size(), value);

    if (error != std::errc{} || ptr != input.data() + input.size())
    {
        std::cout << "\nInvalid number.\n";
        Pause();
        return false;
    }

    return true;
}

bool ConsoleApplication::ConfirmAction(const std::string& message) const
{
    while (true)
    {
        std::cout << message << " (y/n): ";

        std::string choice;

        if (!std::getline(std::cin, choice))
            return false;

        if (choice == "y" || choice == "Y")
            return true;

        if (choice == "n" || choice == "N")
            return false;

        std::cout << "Please enter y or n.\n";
    }
}

std::optional<Date> ConsoleApplication::ReadDate(const std::string& promt) const
{
    std::string input;

    if (!ReadNonEmptyLine(promt, input))
        return std::nullopt;

    try
    {
        return Date(input);
    }
    catch (const std::exception&)
    {
        std::cout << "\nInvalid date. Expected format: DD.MM.YYYY.\n";
        Pause();
        return std::nullopt;
    }
}

bool ConsoleApplication::ReadNonEmptyLine(const std::string& promt, std::string& value) const
{
    std::cout << promt;

    std::string input;

    if (!std::getline(std::cin, input))
        return false;

    const auto first = input.find_first_not_of(" \t\n\r");

    if (first == std::string::npos)
    {
        std::cout << "\nInput cannot be empty.\n";
        Pause();
        return false;
    }

    const auto last = input.find_last_not_of(" \t\n\r");

    value = input.substr(first, last - first + 1);

    return true;
}

std::optional<Time> ConsoleApplication::ReadTime(const std::string& promt) const
{
    std::string input;

    if (!ReadNonEmptyLine(promt, input))
        return std::nullopt;

    try
    {
        return Time(input);
    }
    catch (const std::exception&)
    {
        std::cout << "\nInvalid time. Expected format HH:MM\n";
        Pause();
        return std::nullopt;
    }
}

void ConsoleApplication::PrintCustomer(const Customer& customer) const
{
    std::cout << "ID: " << customer.GetId() << '\n';
    std::cout << "Name: " << customer.GetName() << '\n';
    std::cout << "Phone: " << customer.GetPhone() << '\n';
    std::cout << "VIP: " << (customer.IsVIP() ? "Yes" : "No") << '\n';
}

const char* ConsoleApplication::GetReservationStatusName(const ReservationStatus status) const
{
    switch (status)
    {
        case (ReservationStatus::Confirmed):
            return "Confirmed";
        case (ReservationStatus::Cancelled):
            return "Cancelled";
        case (ReservationStatus::Completed):
            return "Completed";
        default:
            throw std::invalid_argument("Invalid argument exception");
    }
}

void ConsoleApplication::PrintTable(const Table& table) const
{
    std::cout << "Table ID: " << table.GetId() << std::endl;
    std::cout << "Type: " << (table.IsVip() ? "VIP\n" : "Regular\n");
    std::cout << "Capacity: " << table.GetCapacity() << std::endl;
    std::cout << "Active: " << (table.IsActive() ? "YES\n" : "NO\n");
}

void ConsoleApplication::PrintReservation(const Reservation& reservation) const
{
    std::cout << "Reservation ID: #" << reservation.GetId() << std::endl;
    std::cout << "Status: " << GetReservationStatusName(reservation.GetStatus()) << std::endl;
    std::cout << "Date: " << reservation.GetDate() << std::endl;
    std::cout << "Time: " << reservation.GetStartTime() << " - " << reservation.GetEndTime() << std::endl;
    std::cout << "Duration: " << reservation.GetDuration() << " minutes.\n";
    std::cout << "Guest count: " << reservation.GetGuestCount() << std::endl;
    auto customerId = reservation.GetCustomerId();
    const Customer* customer = _reservationService.GetCustomer(customerId);
    if (customer != nullptr)
        std::cout << "Reserved by: " << customer->GetName() << '\n';
    else
        std::cout << "Customer: not found\n";
    std::cout << "\n";
}

ConsoleApplication::ConsoleApplication(const std::string& dbPath, const std::string& schemaPath)
    : _reservationService(dbPath, schemaPath)
{
}

void ConsoleApplication::Run() { RunMainMenu(); }
