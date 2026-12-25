#include "Application/ConsoleApplication.hpp"

int main()
{
    ConsoleApplication app("database/restaurant.db", "database/schema.sql");
    app.Run();
    return 0;
}
