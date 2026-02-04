SELECT title
FROM movies
JOIN stars ON id = movie_id
WHERE person_id IN
(
    SELECT ID
    FROM people
    WHERE name = 'Bradley Cooper'
)
AND movie_id IN
(
    SELECT movie_id
    FROM stars
    WHERE person_id in
    (
        SELECT ID
        FROM people
        WHERE name = 'Jennifer Lawrence'
    )
);
