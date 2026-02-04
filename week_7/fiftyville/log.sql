-- Keep a log of any SQL queries you execute as you solve the mystery.

-- find crime scene discrition
SELECT description
From crime_scene_reports
WHERE month = 7
AND day = 28
AND street = 'Humphrey Street';
-- report 1:
-- | Theft of the CS50 duck took place at 10:15am at the Humphrey Street bakery.
-- Interviews were conducted today with three witnesses who were present at the time
-- – each of their interview transcripts mentions the bakery. |
-- | Littering took place at 16:36. No known witnesses.


-- find the name and transcript of the enterviews
SELECT name, transcript
FROM interviews
WHERE month = 7
AND day = 28
AND transcript LIKE "%bakery%";
-- report 2:
-- Ruth: Sometime within ten minutes of the theft, I saw the thief get into a car in the bakery parking lot and drive away. If you have security footage from the bakery parking lot, you might want to look for cars that left the parking lot in that time frame.
-- Engene: I don't know the thief's name, but it was someone I recognized. Earlier this morning, before I arrived at Emma's bakery, I was walking by the ATM on Leggett Street and saw the thief there withdrawing some money.
-- Raymond: As the thief was leaving the bakery, they called someone who talked to them for less than a minute. In the call, I heard the thief say that they were planning to take the earliest flight out of Fiftyville tomorrow. The thief then asked the person on the other end of the phone to purchase the flight ticket.


-- looking for cars that left the parking lot after the accident
SELECT license_plate, minute
FROM bakery_security_logs
WHERE year = 2023
AND month = 7
AND day = 28
AND hour = 10
AND minute > 15
AND activity = 'exit';
-- report 3: license_plate maybe is = L93JTIZ or 322W7JE or 0NTHK55 because in last report "Ruth" say
-- that the car left the parking after about 10 min.
-- +---------------+--------+
-- | license_plate | minute |
-- +---------------+--------+
-- | 5P2BI95       | 16     |
-- | 94KL13X       | 18     |
-- | 6P58WS2       | 18     |
-- | 4328GD8       | 19     |
-- | G412CB7       | 20     |
-- | L93JTIZ       | 21     |
-- | 322W7JE       | 23     |
-- | 0NTHK55       | 23     |
-- | 1106N58       | 35     |
-- +---------------+--------+


-- get drivers info (report 3) from people table
SELECT *
FROM people
WHERE license_plate IN
(
    SELECT license_plate
    FROM bakery_security_logs
    WHERE year = 2023
    AND month = 7
    AND day = 28
    AND hour = 10
    AND minute > 15
    AND activity = 'exit'
);
-- report 4:
-- +--------+---------+----------------+-----------------+---------------+
-- |   id   |  name   |  phone_number  | passport_number | license_plate |
-- +--------+---------+----------------+-----------------+---------------+
-- | 221103 | Vanessa | (725) 555-4692 | 2963008352      | 5P2BI95       |
-- | 243696 | Barry   | (301) 555-4174 | 7526138472      | 6P58WS2       |
-- | 396669 | Iman    | (829) 555-5269 | 7049073643      | L93JTIZ       |
-- | 398010 | Sofia   | (130) 555-0289 | 1695452385      | G412CB7       |
-- | 449774 | Taylor  | (286) 555-6063 | 1988161715      | 1106N58       |
-- | 467400 | Luca    | (389) 555-5198 | 8496433585      | 4328GD8       |
-- | 514354 | Diana   | (770) 555-1861 | 3592750733      | 322W7JE       |
-- | 560886 | Kelsey  | (499) 555-9472 | 8294398571      | 0NTHK55       |
-- | 686048 | Bruce   | (367) 555-5533 | 5773159633      | 94KL13X       |
-- +--------+---------+----------------+-----------------+---------------+


-- check for ATM transaction before the accident
SELECT account_number, amount
FROM atm_transactions
WHERE year = 2023
AND month = 7
AND day = 28
AND atm_location = "Leggett Street"
AND transaction_type = 'withdraw';
-- report 5:
-- +----------------+--------+
-- | account_number | amount |
-- +----------------+--------+
-- | 28500762       | 48     |
-- | 28296815       | 20     |
-- | 76054385       | 60     |
-- | 49610011       | 50     |
-- | 16153065       | 80     |
-- | 25506511       | 20     |
-- | 81061156       | 30     |
-- | 26013199       | 35     |
-- +----------------+--------+


-- filter report 4 by report 5
SELECT *
FROM people
WHERE license_plate IN
(
    SELECT license_plate
    FROM bakery_security_logs
    WHERE year = 2023
    AND month = 7
    AND day = 28
    AND hour = 10
    AND minute BETWEEN 15 AND 25
    AND activity = 'exit'
)
AND id IN
(
    SELECT person_id
    FROM bank_accounts
    WHERE account_number in
    (
        SELECT account_number
        FROM atm_transactions
        WHERE year = 2023
        AND month = 7
        AND day = 28
        AND atm_location = "Leggett Street"
        AND transaction_type = 'withdraw'
    )
);
-- reprot 6:
-- +--------+-------+----------------+-----------------+---------------+
-- |   id   | name  |  phone_number  | passport_number | license_plate |
-- +--------+-------+----------------+-----------------+---------------+
-- | 396669 | Iman  | (829) 555-5269 | 7049073643      | L93JTIZ       |
-- | 467400 | Luca  | (389) 555-5198 | 8496433585      | 4328GD8       |
-- | 514354 | Diana | (770) 555-1861 | 3592750733      | 322W7JE       |
-- | 686048 | Bruce | (367) 555-5533 | 5773159633      | 94KL13X       |
-- +--------+-------+----------------+-----------------+---------------+


-- filter report 6 by see who from report 6 make a call in that day
SELECT *
FROM people
WHERE phone_number IN
(
    SELECT caller
    FROM phone_calls
    WHERE year = 2023
    AND month = 7
    AND day = 28
    AND duration < 61
    AND caller IN
    (
        SELECT phone_number
        FROM people
        WHERE license_plate IN
        (
            SELECT license_plate
            FROM bakery_security_logs
            WHERE year = 2023
            AND month = 7
            AND day = 28
            AND hour = 10
            AND minute BETWEEN 15 AND 25
            AND activity = 'exit'
        )
        AND id IN
        (
            SELECT person_id
            FROM bank_accounts
            WHERE account_number in
            (
                SELECT account_number
                FROM atm_transactions
                WHERE year = 2023
                AND month = 7
                AND day = 28
                AND atm_location = "Leggett Street"
                AND transaction_type = 'withdraw'
            )
        )
    )
);
-- report 7:
-- +--------+-------+----------------+-----------------+---------------+
-- |   id   | name  |  phone_number  | passport_number | license_plate |
-- +--------+-------+----------------+-----------------+---------------+
-- | 514354 | Diana | (770) 555-1861 | 3592750733      | 322W7JE       |
-- | 686048 | Bruce | (367) 555-5533 | 5773159633      | 94KL13X       |
-- +--------+-------+----------------+-----------------+---------------+


-- geting fiftyville airport name, id
SELECT full_name, id
FROM airports
WHERE city = 'Fiftyville';
-- report 8:
-- +-----------------------------+----+
-- |          full_name          | id |
-- +-----------------------------+----+
-- | Fiftyville Regional Airport | 8  |
-- +-----------------------------+----+


-- geting all time flights in day after the crime
SELECT *
FROM flights
WHERE origin_airport_id = 8
AND year = 2023
AND month = 7
AND day = 29
ORDER BY hour;
-- report 9: the theif run to destination_airport_id = 5 because it's the airport distionation for
-- the earliest fligt in that day
-- +----+-------------------+------------------------+------+-------+-----+------+--------+
-- | id | origin_airport_id | destination_airport_id | year | month | day | hour | minute |
-- +----+-------------------+------------------------+------+-------+-----+------+--------+
-- | 36 | 8                 | 4                      | 2023 | 7     | 29  | 8    | 20     |
-- | 43 | 8                 | 1                      | 2023 | 7     | 29  | 9    | 30     |
-- | 23 | 8                 | 11                     | 2023 | 7     | 29  | 12   | 15     |
-- | 53 | 8                 | 9                      | 2023 | 7     | 29  | 15   | 20     |
-- | 18 | 8                 | 6                      | 2023 | 7     | 29  | 16   | 0      |
-- +----+-------------------+------------------------+------+-------+-----+------+--------+


-- geting the name the flight destionation city
SELECT city
FROM airports
WHERE id = 4;
-- report 10:
-- +---------------+
-- |     city      |
-- +---------------+
-- | New York City |
-- +---------------+


-- geting the info of passengers in that fligt
SELECT *
FROM passengers
WHERE flight_id = 36;
-- report 11:
-- +-----------+-----------------+------+
-- | flight_id | passport_number | seat |
-- +-----------+-----------------+------+
-- | 36        | 7214083635      | 2A   |
-- | 36        | 1695452385      | 3B   |
-- | 36        | 5773159633      | 4A   |
-- | 36        | 1540955065      | 5C   |
-- | 36        | 8294398571      | 6C   |
-- | 36        | 1988161715      | 6D   |
-- | 36        | 9878712108      | 7A   |
-- | 36        | 8496433585      | 7B   |
-- +-----------+-----------------+------+


-- see who from the passengers be in report 7
SELECT *
FROM people
WHERE
(
    -- back to report 7:
    phone_number = '(770) 555-1861'
    OR phone_number = '(367) 555-5533'
)
AND id IN
(
    SELECT p.id
    FROM people p
    JOIN passengers pc ON p.passport_number = pc.passport_number
    WHERE flight_id = 36
);
-- report 12:
-- +--------+--------+----------------+-----------------+---------------+
-- |   id   |  name  |  phone_number  | passport_number | license_plate |
-- +--------+--------+----------------+-----------------+---------------+
-- | 686048 | Bruce  | (367) 555-5533 | 5773159633      | 94KL13X       |
-- +--------+--------+----------------+-----------------+---------------+


-- get the name of The ACCOMPLICE that helped Bruce
SELECT *
FROM people
WHERE phone_number IN
(
    SELECT receiver
    FROM phone_calls
    WHERE caller = '(367) 555-5533'
    AND year = 2023
    AND month = 7
    AND day = 28
    AND duration < 61
);
-- report 13:
-- +--------+-------+----------------+-----------------+---------------+
-- |   id   | name  |  phone_number  | passport_number | license_plate |
-- +--------+-------+----------------+-----------------+---------------+
-- | 864400 | Robin | (375) 555-8161 | NULL            | 4V16VO0       |
-- +--------+-------+----------------+-----------------+---------------+
