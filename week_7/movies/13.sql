SELECT DISTINCT name
FROM people
JOIN stars ON id = person_id
WHERE movie_id IN
(
    SELECT movie_id
    FROM stars
    JOIN people p2 ON person_id = p2.id
    WHERE p2.name = 'Kevin Bacon'
    AND p2.birth = 1958
)
AND name != 'Kevin Bacon';
