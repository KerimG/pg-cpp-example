#include <iostream>
#include <pqxx/pqxx>

int main()
{
  try
  {
    // Connect to PostgreSQL database
    pqxx::connection conn(
        "host=localhost port=5432 dbname=mockeroo user=postgres password=mysecretpassword");

    if (!conn.is_open())
    {
      std::cerr << "Failed to open database connection!" << std::endl;
      return 1;
    }

    // Cursors require a transaction (not autocommit)
    pqxx::work work{conn};
    pqxx::stateless_cursor<pqxx::cursor_base::read_only, pqxx::cursor_base::owned>
        cursor{work, "SELECT * FROM mock_data", "mock_data_cursor", false};

    std::cout << "Connected to database!" << std::endl;

    long long sum = 0;

    for (int i = 0; true; i += 10)
    {
      // Fetch a batch of rows from the cursor
      pqxx::result batch = cursor.retrieve(i, i + 10);

      if (batch.empty())
      {
        break; // no more rows
      }

      for (const auto &row : batch)
      {
        // Access fields by name; adjust type if your id is BIGINT
        int id = row["id"].as<int>();
        sum += id;
      }
    }

    std::cout << "Done fetching data." << std::endl;
    std::cout << "Sum of IDs: " << sum << std::endl;
  }
  catch (const std::exception &e)
  {
    std::cerr << "Database error: " << e.what() << std::endl;
    return 1;
  }

  return 0;
}
