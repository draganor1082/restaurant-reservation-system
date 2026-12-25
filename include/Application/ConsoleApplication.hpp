#pragma once
#include "Services/ReservationService.hpp"

class ConsoleApplication
{
   private:
    ReservationService _reservationService;

    // Application control
    void RunMainMenu();
    void ShowMainMenu() const;

    // Customer management
    void ShowCustomersMenu() const;
    void RunCustomersMenu();

    // Customer operations
    void FindCustomerById();
    void AddNewCustomer();
    void ViewCustomerReservations();
    void DeleteCustomer();

    // Table management
    void ShowTablesMenu() const;
    void RunTablesMenu();

    void FindTableById();
    void AddRegularTable();
    void AddVIPTable();
    void ViewTableSchedule();
    void ViewAvailableTimeSlots();
    void DeleteTable();

    // Reservation management
    void ShowReservationsMenu() const;
    void RunReservationsMenu();

    void FindReservationById();
    void SearchReservationsByCustomer();
    void SearchReservationsByTable();

    void CreateReservation();
    void CreateReservationAutomatically();
    void FindAlternativeReservationTime();

    void ModifyReservationDateTime(unsigned int reservationId);
    void ModifyReservationCustomer(unsigned int reservationId);
    void ModifyReservationTable(unsigned int reservationId);
    void ModifyReservationGuestCount(unsigned int reservationId);

    void CancelReservation();
    void DeleteReservation();

    // Modify reservation submenu
    void ShowModifyReservationMenu() const;
    void RunModifyReservationMenu();

    // Display utilities
    void PrintReservations(const std::vector<unsigned int>& history) const;

    // UI utilities
    void ClearScreen() const;
    void Pause() const;
    void ShowNotImplemented(const std::string& feature) const;

    // Input utilities
    bool ReadUnsignedInt(const std::string& prompt, unsigned int& value) const;
    std::optional<Date> ReadDate(const std::string& promt) const;
    bool ReadNonEmptyLine(const std::string& promt, std::string& value) const;
    std::optional<Time> ReadTime(const std::string& promt) const;

    bool ConfirmAction(const std::string& message) const;

    // Display utilities
    void PrintCustomer(const Customer& customer) const;
    const char* GetReservationStatusName(const ReservationStatus status) const;
    void PrintTable(const Table& table) const;
    void PrintReservation(const Reservation& reservation) const;

   public:
    ConsoleApplication(
        const std::string& dbPath,
        const std::string& schemaPath);  // use first constructor if you want to save data in the database
    ConsoleApplication();                // use second constructor if you want to keep data in the heap

    void Run();
};
