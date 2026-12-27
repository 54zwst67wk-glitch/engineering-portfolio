# Film, TV and video game analysis with SQL

Fourth-year database practical at North-West University • MariaDB • XAMPP

How does a series change from season to season when some episodes receive many more votes than others? I joined episodes to ratings and weighted each episode by its vote count. I also used joins, nested queries and grouped counts to analyse games, films and credits.

## Season results

For series `tt0364845`, 507 of 508 episodes matched a ratings record. Season 21 had the highest weighted score (8.4), while season 20 had the lowest (7.6). [See all 23 seasons](season_ratings.csv).

Each season's score is the sum of the episode ratings multiplied by their vote counts, divided by the total votes. The inner join excludes an episode with no matching rating. This estimates a vote-weighted score from episode averages, not an official series rating.

## Try all six queries

1. Open a fresh, empty database in MariaDB. The original coursework used MariaDB 10.4.32.
2. Run [demo.sql](demo.sql) once to create seven small tables with fictional records.
3. Run [queries.sql](queries.sql) in the same database. Compare the result sets below.

| Query | Expected demo result | What to check |
|---|---|---|
| Video game ranking | Sky Maze, 8.2 | A game with 9,999 votes misses the cutoff even at 9.9. |
| Movie title languages | Tide, 2 | Duplicate language codes count once. These are title metadata, not verified dubbed versions. |
| Episode totals | Demo Series, 3 | Episodes without ratings still count here. |
| Directors | Sam Example, 1 | Only the first listed director of each qualifying film counts. |
| Acting credits | Jo Example, 1 | The director credit is excluded. |
| Season rating | Season 1, 8.5 | Ratings of 7 and 9 with 100 and 300 votes give 8.5. |

## Verification and scope

The portfolio version adds deterministic tie breaks, explicit missing-value handling and a guard against dividing by zero. The six demo results were checked in SQLite with equivalents for MariaDB's CONCAT and SUBSTRING_INDEX. The original console session ran in MariaDB.

Query 6 was independently checked against the coursework episode and ratings exports in SQLite. All 23 rounded values matched the original session. The other five original rankings could not be recreated from the available 1,000-row title sample. For example, it contains no games or 2025 films. The CSV contains only aggregate results. Raw dumps and machine-specific terminal logs are excluded.

To use a complete compatible dataset, run only queries.sql against a separate database with the seven matching tables. Do not load the demo into a populated database. The original dumps include DROP TABLE statements.
