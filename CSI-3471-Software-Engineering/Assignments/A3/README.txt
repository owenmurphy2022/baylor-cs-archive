Regarding the Vending Machine System Sequence Diagram.

The following were taken into consideration when trying to add loops:

	- What if the user enters invalid itemID or item is out of stock?
		- the "enterItem()" could be a loop but adding one would be unecessary and obscure the main focus.
	- What if the user wants to buy > 1 item ?
		- the user can simply repeat the process again.
		- putting a loop over the whole SSD would simply be unreasonable and unjustifiable. 


As the points mentions, serious consideration was taken into trying to add a loop. However, one was not able to be justified to put into SSD, due to nature of vending machine.