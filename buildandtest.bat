@echo off
python build.py -c vs1998 --configuration release --for-reccmp build
cd build
reccmp-reccmp --target %1
cd ..
