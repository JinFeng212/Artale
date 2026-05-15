echo '----------------< Patching Exefile start >----------------'

echo "Packing Executable file, Please wait a minute..."
echo '-----------------------------------------------------------'

echo 'Current Directory:' %cd%
cd ../Packer/VMP
echo 'Current Directory:' %cd%

echo ***********======== Packing AutoUI.exe  ==========********

VMProtect_Con ../../bin/MapleMpro.exe ../../bin/MapleMpro_.exe MapleMpro.exe.vmp
cd ../../
cd bin
del MapleMpro.exe
ren MapleMpro_.exe MapleMpro.exe

echo 'Success'