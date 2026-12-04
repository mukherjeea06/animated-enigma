Writeup for Barber Shop

1. Only 1 barber:
./barber 4 - have 4 chairs in the waiting room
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

This is working as expected. There are customers threads being created and they are proportionate with getting haircuits. I avoided the rendevous error as every since "barber is done" is printing before "customer leaves with new haircut". This is because they are blocked on the Zem_wait(&haircut_done).
The barber waits for in_chair before cutting as well, which ensures that customer doesn't leave without a haircut.

2. Multiple barbers
I thought that this would be accomplished by having multiple barber threads but I realized that the shared in_chair and haircut_done semaphore breaks when there is more than 1 barber. If barber A posts haircut_done while barber B is still cutting, the semaphore can wake the customer being cut by B, and that customer leaves before their haircut is finished.
I thought a way to solve this would be through a customer waiting queue in order and individual customer semaphores. The customers had their own barber_ready, in_chair, and haircut_done semaphore. A barber needed to know which customer to signal, so customers add their id to a queue when they sit in the waiting room, and the barber takes the next id from that queue. The barber would then only post that customer's semaphore. 

Testing: I ran it with 3 barbers. Multiple barbers were able to cut hair at the same time, and the output "barber b is cutting hair for customer N" appears before "customer N leaves with a brand new haircut", which means that none of the customers are leaving with half completed haircuts When the waiting room is full, the new customers are turned away.