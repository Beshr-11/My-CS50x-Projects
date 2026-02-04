SELECT title
FROM movies
JOIN ratings ON id = movie_id
WHERE movie_id IN
(
    SELECT movie_id
    FROM stars
    JOIN people ON person_id = id
    WHERE id IN
    (
        SELECT id
        FROM people
        WHERE name = 'Chadwick Boseman'
    )
)
ORDER BY rating DESC
LIMIT 5;
