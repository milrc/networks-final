# Networks Final - A Simple Multiplayer Game
## Write-Up 
The goal of this project is to take a simple top-down 2D game and create a simple chat-room experience from it. Users connect to the server, chat with eachother, and gift eachother hats.

Players will have randomized id's that determine their outfits. These id's will be transferred from peer-to-peer to ensure each player is seen the exact same way from different game instances.

ENet will help us handle UDP packets. Connections, disconnections, and messages should work through the processing stage, and specific packet data types will be handled afterward. Packets will include player transform data, gifting status, and messages.

## Conclusion
The game turned out incredibly simple, but allows for many instances of peers to connect as planned! Gifting is incredibly simple, simply interacting with a player holding out a hat will engage the gifting interaction, sending the appropriate packet. Chatting is effective! Having chat messages appear directly above players enhances the social experience of the game.

# Credits
## The Fortress and Forest Asset Pack
The Fortress and Forest Asset Pack was created by Printer_Not_Found at printer-not-found.itch.io \
Copyright © 2026 Printer_Not_Found. \
Permission is granted to use these assets in personal and commercial projects. \
The assets may be modified and incorporated into finished products. \
Redistribution, resale, sublicensing, or sharing of the original asset files is prohibited.
