-- 1. Highest-rated video games with at least 10,000 votes
SELECT b.primaryTitle, b.startYear, r.averageRating, r.numVotes
FROM basics b JOIN ratings r ON b.tconst = r.tconst
WHERE b.titleType = 'videoGame' AND r.numVotes >= 10000
ORDER BY r.averageRating DESC, r.numVotes DESC, b.tconst
LIMIT 10;

-- 2. Count distinct recorded title languages, excluding missing values
SELECT b.primaryTitle, COUNT(DISTINCT a.language) AS languageCount
FROM akas a JOIN basics b ON a.titleId = b.tconst
WHERE b.titleType = 'movie' AND a.language IS NOT NULL
  AND a.language <> CONCAT(CHAR(92), 'N')
GROUP BY a.titleId, b.primaryTitle
ORDER BY languageCount DESC, a.titleId
LIMIT 10;

-- 3. Top five series by episode count
SELECT b.primaryTitle, COUNT(*) AS totalEpisodes
FROM episode e JOIN basics b ON e.parentTconst = b.tconst
GROUP BY e.parentTconst, b.primaryTitle
ORDER BY totalEpisodes DESC, e.parentTconst
LIMIT 5;

-- 4. First-listed directors on qualifying 2025 films
SELECT n.primaryName, x.movieCount
FROM (
    SELECT SUBSTRING_INDEX(c.directors, ',', 1) AS directorId, COUNT(*) AS movieCount
    FROM basics b JOIN ratings r ON b.tconst = r.tconst
    JOIN crew c ON b.tconst = c.tconst
    WHERE b.titleType = 'movie' AND b.startYear = 2025 AND r.numVotes >= 1000
      AND c.directors <> CONCAT(CHAR(92), 'N')
    GROUP BY directorId
    ORDER BY movieCount DESC, directorId
    LIMIT 5
) x JOIN namebasics n ON x.directorId = n.nconst
ORDER BY x.movieCount DESC, n.nconst;

-- 5. Acting credits in highly rated 2025 films with over 50,000 votes
SELECT n.primaryName, x.movieCount
FROM (
    SELECT p.nconst, COUNT(*) AS movieCount
    FROM (
        SELECT b.tconst FROM basics b JOIN ratings r ON b.tconst = r.tconst
        WHERE b.titleType = 'movie' AND b.startYear = 2025
          AND r.averageRating > 7.5 AND r.numVotes > 50000
    ) m JOIN principals p ON m.tconst = p.tconst
    WHERE p.category IN ('actor','actress')
    GROUP BY p.nconst
    ORDER BY movieCount DESC, p.nconst
    LIMIT 5
) x JOIN namebasics n ON x.nconst = n.nconst
ORDER BY x.movieCount DESC, n.nconst;

-- 6. Vote-weighted season ratings for the selected series
SELECT e.seasonNumber,
       ROUND(1.0 * SUM(r.averageRating * r.numVotes)
             / NULLIF(SUM(r.numVotes), 0), 1) AS weightedRating
FROM episode e JOIN ratings r ON e.tconst = r.tconst
WHERE e.parentTconst = 'tt0364845'
GROUP BY e.seasonNumber
ORDER BY e.seasonNumber;
