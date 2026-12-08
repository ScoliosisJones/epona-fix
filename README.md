# Epona Fix

A small Dusklight native mod that works around a bug where, with **Free Camera** enabled, right-stick camera rotation is much faster while riding Epona.

It hides the C-stick from the horseback camera while Free Camera is controlling the view, so only Free Camera handles manual rotation. Automatic horseback camera follow is unchanged.

This is a temporary workaround. The proper fix belongs in Dusklight itself (`src/d/d_camera.cpp`).

## Known limitation

Free Camera only takes over after the stick has moved, so the first stick push after enabling Free Camera can still be applied once by the horseback camera.
