# Personal Space Guardian (PSG)

![Personal Space Guardian exhibit photo](./hciImg.jpg)

Personal Space Guardian (PSG) is a wearable interactive installation that extends a person's aura into a visible and playful zone of protection. Visitors are warned not to come too close, but they are free to take the risk. If they cross the boundary, the system reacts by aiming a water pistol and firing when they enter the closest range.

The project explores the idea of the extended body. Instead of treating personal space as an invisible social rule, PSG turns it into an active and expressive interface that behaves like a sixth sense.

## Concept

We designed PSG to make people curious, slightly cautious, and willing to test the boundary. The goal was not to create fear, but playful tension. Visitors could approach the wearer, trigger the system, and discover the outcome through interaction.

At the exhibition, the project worked as both a spectacle and a conversation starter. Once people noticed how quickly the device reacted to movement, they became much more engaged and started asking questions about the sensors, mechanics, and overall concept.

## Hardware

- Arduino main board
- 3 ultrasonic distance sensors
- 1 high-torque servo motor for rotation
- 1 regular servo motor for the trigger
- Water pistol
- SD card reader and speaker for sound playback
- Power bank
- AA battery pack
- AAA battery pack
- Breadboard
- Styrofoam helmet structure with decorative elements

## Interaction Logic

The three ultrasonic sensors detect movement around the wearer with a range of up to 4 meters.

- Within 100 cm: audio feedback is played through the SD card reader and speaker.
- Within 80 cm: the rotation servo turns the water gun toward the detected direction.
- Within 40 cm: the trigger servo pulls the water pistol trigger and fires.

To make the behavior more stable, the rotation pauses while the firing mechanism is active. A 2 cm buffer between sensor readings is also used to reduce noise and avoid false triggers.

## Exhibition Reflection

At first, audience engagement was limited because the installation was placed at the entrance rather than inside the building, which created some confusion for first-time visitors. To attract more attention, we actively demonstrated the water gun behavior and supported the installation with additional visual material explaining the project.

Once people noticed it, they responded very positively. They were surprised by how fast the rotating servo could aim, and getting sprayed by the water gun became a memorable and playful part of the experience. Visitors were especially interested in how the system tracked direction and translated sensor input into action.

There were a few technical interruptions during the exhibition because some components needed to be reattached with hot glue, but overall the installation worked well and created strong engagement.

## Demo Video

Watch the project demo here:

https://youtu.be/4rxyHAeQiDo?si=zaol8CLOvQeoqBE5

## Repository Contents

- `PSG.ino`: Arduino sketch for the project
- `hciImg.jpg`: project photo used in this README
