Writeup for Barber Shop

1. Only 1 barber:
./barber 4
barber is waiting for a customer
customer 0 arrives
customer 0 sits in the waiting room
customer 0 is getting a haircut wohooo
barber is cutting hair
customer 1 arrives
customer 1 sits in the waiting room
customer 2 arrives
customer 2 sits in the waiting room
barber is done
barber is waiting for a customer
customer 1 is getting a haircut wohooo
barber is cutting hair
customer 1 leaves with a brand new haircut
customer 3 arrives
customer 3 sits in the waiting room
customer 4 arrives
customer 4 sits in the waiting room
barber is done
barber is waiting for a customer
customer 0 leaves with a brand new haircut
customer 2 is getting a haircut wohooo
barber is cutting hair
customer 5 arrives
customer 5 sits in the waiting room
customer 6 arrives
customer 6 sits in the waiting room
barber is done
barber is waiting for a customer
customer 2 leaves with a brand new haircut
customer 3 is getting a haircut wohooo
barber is cutting hair
customer 7 arrives
customer 7 sits in the waiting room
barbershop is sadly closed :(

This is working as expected. There are customers threads being created and they are proportionate with getting haircuits. I avoided the rendevous errro as every since "barber is done" is printing before "customer leaves with new haircut". This is because they are blocked on the Zem_wait(&haircut_done).
The barber waits for in_chair before cutting as well, which ensures that customer doesn't leave without a haircut.