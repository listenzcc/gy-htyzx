# Offline Installization

With conda-pack, you create the complete environment on a connected Windows machine, transfer it to the offline machine, and run it there without downloading packages. For example, on the build machine:

```sh
conda activate $envName
conda install -c conda-forge conda-pack
conda-pack -n $envName -o $envName-offline.zip
```

Install conda-pack by

```sh
conda install -n $envName -c conda-forge conda-pack
```

Copy the archive and the project files to the offline machine, extract both, run conda-unpack once in the extracted environment, then launch the app using that environment’s python.exe. Keep data and db as writable project folders; they hold runtime state, rather than just packaged application assets.

Build for the same Windows architecture as the offline target, and test the extracted copy on a machine with networking disabled. One project-specific detail to account for: main.py starts with NiceGUI reload enabled by default, so the launch mode should disable reload for deployment.
