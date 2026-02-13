all:
	echo "use Make open_address || Make closed_address"

open_address:
	gcc -g -Wall -Wextra -o bin/hashtable_open main.c hashtable_open.c && ./bin/hashtable_open

closed_address:
	gcc -g -Wall -Wextra -o bin/hashtable_closed main.c hashtable_closed.c && ./bin/hashtable_closed
