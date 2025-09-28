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
    pqxx::work txn{conn};
    std::cout << "Connected to database!" << std::endl;

    // Name your cursor and pick a fetch size
    constexpr int FETCH_SIZE = 1000;
    const std::string cursor_name = "mock_data_cursor";

    // Declare a read-only cursor for your query
    txn.exec(
        "DECLARE " + cursor_name +
        " NO SCROLL CURSOR FOR "
        "SELECT * FROM mock_data");

    long long sum = 0;

    while (true)
    {
      // Fetch a batch of rows from the cursor
      pqxx::result batch =
          txn.exec("FETCH " + std::to_string(FETCH_SIZE) + " FROM " + cursor_name);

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

    // Close the cursor explicitly (optional; transaction end would also close it)
    txn.exec("CLOSE " + cursor_name);

    // Commit the transaction
    txn.commit();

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
