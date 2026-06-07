-- Keep a log of any SQL queries you execute as you solve the mystery.
-- Step 1: Find the crime scene report for the theft
SELECT *
FROM crime_scene_reports
WHERE year = 2025
  AND month = 7
  AND day = 28
  AND street = 'Humphrey Street';


-- Step 2: Check interviews conducted on the same day for clues
SELECT *
FROM interviews
WHERE year = 2025
  AND month = 7
  AND day = 28;


-- Step 3: Look at bakery security logs around the time of theft (10:15 - 10:25)
SELECT *
FROM bakery_security_logs
WHERE year = 2025
  AND month = 7
  AND day = 28
  AND hour = 10
  AND minute BETWEEN 15 AND 25;


-- Step 4: Identify people from license plates seen leaving bakery
SELECT *
FROM people
WHERE license_plate IN (
    SELECT license_plate
    FROM bakery_security_logs
    WHERE year = 2025
      AND month = 7
      AND day = 28
      AND hour = 10
      AND minute BETWEEN 15 AND 25
);


-- Step 5: Check ATM withdrawals on the same day (Fifer Street clue)
SELECT *
FROM atm_transactions
WHERE year = 2025
  AND month = 7
  AND day = 28
  AND transaction_type = 'withdraw';


-- Step 6: Match people with bank accounts who made withdrawals
SELECT *
FROM people
WHERE id IN (
    SELECT person_id
    FROM bank_accounts
    WHERE account_number IN (
        SELECT account_number
        FROM atm_transactions
        WHERE year = 2025
          AND month = 7
          AND day = 28
          AND transaction_type = 'withdraw'
    )
);


-- Step 7: Find intersection of bakery suspects and ATM suspects
SELECT *
FROM people
WHERE license_plate IN (
    SELECT license_plate
    FROM bakery_security_logs
    WHERE year = 2025
      AND month = 7
      AND day = 28
      AND hour = 10
      AND minute BETWEEN 15 AND 25
)
AND id IN (
    SELECT person_id
    FROM bank_accounts
    WHERE account_number IN (
        SELECT account_number
        FROM atm_transactions
        WHERE year = 2025
          AND month = 7
          AND day = 28
          AND transaction_type = 'withdraw'
    )
);


-- Step 8: Check phone calls less than 60 seconds (accomplice clue)
SELECT *
FROM phone_calls
WHERE year = 2025
  AND month = 7
  AND day = 28
  AND duration < 60;


-- Step 9: Match suspects who made short calls
SELECT *
FROM people
WHERE phone_number IN (
    SELECT caller
    FROM phone_calls
    WHERE year = 2025
      AND month = 7
      AND day = 28
      AND duration < 60
);


-- Step 10: Narrow down final suspect (intersection of all clues)
SELECT *
FROM people
WHERE license_plate IN (
    SELECT license_plate
    FROM bakery_security_logs
    WHERE year = 2025
      AND month = 7
      AND day = 28
      AND hour = 10
      AND minute BETWEEN 15 AND 25
)
AND id IN (
    SELECT person_id
    FROM bank_accounts
    WHERE account_number IN (
        SELECT account_number
        FROM atm_transactions
        WHERE year = 2025
          AND month = 7
          AND day = 28
          AND transaction_type = 'withdraw'
    )
)
AND phone_number IN (
    SELECT caller
    FROM phone_calls
    WHERE year = 2025
      AND month = 7
      AND day = 28
      AND duration < 60
);


-- Step 11: Find earliest flight on July 29 (escape clue)
SELECT *
FROM flights
WHERE year = 2025
  AND month = 7
  AND day = 29
ORDER BY hour, minute
LIMIT 1;


-- Step 12: Get passengers on that flight
SELECT *
FROM passengers
WHERE flight_id = (
    SELECT id
    FROM flights
    WHERE year = 2025
      AND month = 7
      AND day = 29
    ORDER BY hour, minute
    LIMIT 1
);


-- Step 13: Match suspect with passenger list
SELECT *
FROM people
WHERE passport_number IN (
    SELECT passport_number
    FROM passengers
    WHERE flight_id = (
        SELECT id
        FROM flights
        WHERE year = 2025
          AND month = 7
          AND day = 29
        ORDER BY hour, minute
        LIMIT 1
    )
);


-- Step 14: Identify accomplice (receiver of the short call)
SELECT *
FROM people
WHERE phone_number IN (
    SELECT receiver
    FROM phone_calls
    WHERE caller IN (
        SELECT phone_number
        FROM people
        WHERE id IN (
            -- final suspect IDs from Step 10
            SELECT id
            FROM people
            WHERE license_plate IN (
                SELECT license_plate
                FROM bakery_security_logs
                WHERE year = 2025
                  AND month = 7
                  AND day = 28
                  AND hour = 10
                  AND minute BETWEEN 15 AND 25
            )
            AND id IN (
                SELECT person_id
                FROM bank_accounts
                WHERE account_number IN (
                    SELECT account_number
                    FROM atm_transactions
                    WHERE year = 2025
                      AND month = 7
                      AND day = 28
                      AND transaction_type = 'withdraw'
                )
            )
            AND phone_number IN (
                SELECT caller
                FROM phone_calls
                WHERE year = 2025
                  AND month = 7
                  AND day = 28
                  AND duration < 60
            )
        )
    )
    AND year = 2025
    AND month = 7
    AND day = 28
    AND duration < 60;
