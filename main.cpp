#include <iostream>
#include <pqxx/pqxx>

int main()
{
    try
    {
        // Connect to PostgreSQL database
        pqxx::connection conn("host=localhost port=5432 dbname=mockeroo user=postgres password=mysecretpassword");

        if (!conn.is_open())
        {
            std::cerr << "Failed to open database connection!" << std::endl;
            return 1;
        }

        // Start a non-transactional query
        pqxx::work txn(conn);
        std::cout << "Connected to database!" << std::endl;

        // for (int i = 0; i < 10; ++i)
        // {
        // Declare a cursor to fetch data row by row
        pqxx::result result = txn.exec("SELECT * FROM mock_data");

        long int sum = 0;

        // Iterate through the result set
        for (const auto &row : result)
        {
            // Access the fields by name
            int id = row["id"].as<int>();

            // Sum the IDs
            sum += id;
        }

        // Close connection automatically when `conn` goes out of scope
        std::cout << "Done fetching data." << std::endl;
        std::cout << "Sum of IDs: " << sum << std::endl;
        // }
    }
    catch (const std::exception &e)
    {
        std::cerr << "Database error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
