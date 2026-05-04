# NORFreehit

NORFreehit is an iteration of !Freehit, a first person shooter game. The difference in the version of the new game is the addition of PCG and the mechanic of changing dimension. The new dimension will be where you can get the weapon from and can be tweaked using a data asset to have either a fixed, random or persistent run for the level. The level/dimension can be switched at any time currently
![FirstImage](Screenshot/First.png)

# Controls
- WASD to move
- Mouse to look around
- Left Mouse click to shoot
- Space to Jump
- Escape to quit game
- E to Switch Dimension
![SecondImage](Screenshot/Second.png)


# AI Behaviors
I created two AI and both are enemy types. The first enemy has the similar behavior to a regular guard AI. It will patrol a path and when it sees the player,
it will chase the player and if it is in attack range it will attack the player. Once the player goes out of sight, the enemy will go back to patrolling.
![ThirdImage](Screenshot/Third.png)
The second AI is a little obscure, when the AI sees the player, it tries to get away from the player. Once the player is no longer visible, it will go to
trigger chaos on the level. The final behavior is a a random transition between random placement and self implosion.

# PCG
I have used PCG to create the setup for the alternate dimesnion. The data asset is used to fetch the required data on how many obstacles, collectibles and AI needs to be placed on the level. I have added the seed behavior to the data asset as well and it will be fetched at runtime and be updated based on what the Seed mode will be giving more flexibility for the designers to edit and play around the values.