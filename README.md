# Double-Wishbone-Suspension
# Double Wishbone Suspension Geometry Simulator

A C++/OpenGL app for exploring how double wishbone suspension geometry responds to bump and roll, using inverse kinematics.

![3D view of the car on the grid](images/overview.png)

## Quick guide

Configure Suspension parameters, inputs and view roll center and tire camber info on The **Suspension Data** Menu

### 1. Configure the suspension

![Suspension configuration and input controls](images/configuration.png)

Open **Suspension Configuration** to see the current geometry. Set the values below, then click **Configure**.

| Setting | Meaning |
|---|---|
| Tyre Camber | Initial camber angle (degrees) |
| Lower Wishbone Len | Length of the lower wishbone (mm) |
| Wishbone Dist | Distance between the wishbone connectors on car (mm) |

### 2. Apply inputs

Open **Input** to control the simulation.

| Control | Action |
|---|---|
| Bump Animation | Toggles an animated bump |
| Enable Steering | Steer with A and D keys |
| Apply Roll | Enter a roll value and click **Apply** |
| Apply Bump | Enter a bump in cm and click **Apply** |
| Ride Height | Preview a center relative to current roll center (m) |
| Set As Default | Saves the current setup as the default |

### 3. Study the response

![Response to an applied roll](images/roll.png)

The panel reports:

- **Bump Applied** and **Scrub** (mm)
- **Roll Applied** (degrees)
- **Right Camber** and **Left Camber** (degrees)
- **Roll Axis** position, as a pair of coordinates

The 2D diagram shows the chassis (white), wishbones (yellow) and tyres (black), so you can see how the geometry moves.

![Camber readouts and 2D suspension diagram](images/readouts.png)
