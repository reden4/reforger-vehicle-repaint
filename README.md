<p align="center">
  <img src="https://github.com/user-attachments/assets/251cd610-a507-4cfe-a876-80813c5fc5de"
       alt="vehicle repaint logo"
       width="300" />
</p>

# Vehicle Repaint

Have unlisted this mod whilst fixing a few issues. Link if still needed: https://reforger.armaplatform.com/workshop/6A04FEA53FEA8B29-VehicleRepaint

Vehicle Repaint enables you to repaint vehicles in Arma Reforger. Currently, the repaint is limited to switching to colors of vehicles already in the game.
Current limitation - vehicle inventory must be empty before the repaint can be performed. For this reason, only civilian vehicles have been included until transfer of inventory is implemented.

## How to use
A vehicle must be near a Vehicle Repaint Station (signpost) to be repainted.

- Conflict: Build a <b>Vehicle Repaint Station</b>:
<img width="1818" height="860" alt="Screenshot 2026-08-07 003113" src="https://github.com/user-attachments/assets/251b8bc5-80ce-492b-8819-54e3aae127b3" />


or

- Game Master: Spawn in a <b>Vehicle Repaint Station</b> (note the inclusion of a "Repaint Enabled" Trait to make searching easier):

<img width="1621" height="716" alt="image" src="https://github.com/user-attachments/assets/aa502f35-b7e3-4ad8-8a9b-c531fa24dede" />

As long as your vehicle is within 5 meters of the sign, you will get an action prompt at the front of the vehicle to Repaint Vehicle:

<img width="1821" height="894" alt="image" src="https://github.com/user-attachments/assets/77175589-0b1d-493a-915a-1c0d9f1e20d9" />

When you press the prompt, you are shown a dialog box to choose which color you would like to repaint to:

<img width="1822" height="898" alt="image" src="https://github.com/user-attachments/assets/f14bc79d-5e64-4839-a4c9-ab9b3c5d5eba" />

This is a scrollable list. If you select a color, the box will be closed and your vehicle will be repainted:

<img width="1823" height="897" alt="image" src="https://github.com/user-attachments/assets/1a92c97a-d55b-494d-b03f-9dae5df63c94" />

## Mod authors: How to add support for other vehicles/add more options to the list

Add a `REDEN_VehicleVariantComponent` to the vehicle, if this is for a new vehicle (or if adding more options to an already supported vehicle, simply find the component):
<img width="2256" height="1269" alt="image" src="https://github.com/user-attachments/assets/68b5aebb-6427-4f30-98d7-5a3e81195e23" />

Type in a `Vehicle Name`. This is what will show at the top of the dialog box:
<img width="2256" height="1269" alt="image" src="https://github.com/user-attachments/assets/b7af1361-c7e0-4c40-b6ea-4fda22ac39dc" />

Add variants to the list. Fill in the `Resource Name` (this is how the mod will know what vehicle to spawn in), `Display Name` (colour name shown in dialog box), and `Image` (preview shown in dialog box. Must be a `.edds` file, should be 400x300 to match the size of the image previews from vanilla Reforger):
<img width="2254" height="1237" alt="image" src="https://github.com/user-attachments/assets/0940258f-3ffb-4103-8c9a-aca29e145d7b" />

To make the vehicle filterable by the "Repaint Enabled" Trait in the Game Master entity menu, add `REPAINT_ENABLED` to `Authored Labels` in the vehicle's `SCR_EditableVehicleComponent`:
<img width="2256" height="1232" alt="image" src="https://github.com/user-attachments/assets/5e46a9f6-6c06-4766-9027-5238ffb35d23" />

Add an action to the vehicle, to make the "Repaint Vehicle" context option available:
Find the vehicle's `ActionsManagerComponent`. Add a `REDEN_VehicleVariantUserAction` item to `Additional Actions`. Add an item to `Parent Context List`; this will be where you want the context action to appear. The vehicles in this mod have usually been set to `hood_front`.
Untick `Loop Action`. Set `Shown in Vehicle State` to `NOT_IN_VEHICLE`. Untick `Same Vehicle Only`.
<img width="2357" height="1279" alt="image" src="https://github.com/user-attachments/assets/178f18ab-50f0-4eae-b7a3-fe9d4737d1b0" />
