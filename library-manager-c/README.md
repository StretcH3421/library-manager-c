A simple C command-line tool for managing your personal reading journal. Add books with details and list them with filters.

LIBRARY MANAGER - COMMAND LINE ARGUMENTS
====================================================================================================]
ARGUMENT | TYPE | REQUIRED | DESCRIPTION
-----------------------------------+-----------------+----------+-----------------------------------
[ COMMANDS FOR ADDING A NEW BOOK |new|]
-----------------------------------+-----------------+----------+-----------------------------------
--name TITLE | char* | Yes | Set the book title.
--author NAME | char* | Yes | Set the author's name.
--genre GENRE | char* | Yes | Set the book genre.
--start DATE | char* (ISO) | Yes | Set start date (ISO 8601).
--end DATE | char* (ISO) | No | Set finish date (ISO 8601).
--score RATING | int | No | Set rating (1-5, 5 is best).
--note TEXT | char* | No | Set an additional note.
| | |
-----------------------------------+-----------------+----------+-----------------------------------
[ COMMANDS FOR LISTING & FILTERING |list| ]
-----------------------------------+-----------------+----------+-----------------------------------
--genre GENRE | char\* | No | Show only books of this genre.
--reading | flag | No | Show books currently reading.
--completed | flag | No | Show books that are finished.
--score RATING | int | No | Show books with score >= input.
====================================================================================================]
