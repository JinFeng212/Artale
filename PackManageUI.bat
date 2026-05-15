echo '----------------< Patching Exefile start >----------------'

echo "Packing Executable file, Please wait a minute..."
echo '-----------------------------------------------------------'

echo 'Current Directory:' %cd%
cd ../Packer/VMP
echo 'Current Directory:' %cd%

echo ***********======== Packing ManageUI.exe  ==========********

VMProtect_Con ../../bin/MapleManager.exe ../../bin/MapleManager_.exe MapleManager.exe.vmp
cd ../../
cd bin
del MapleManager.exe
ren MapleManager_.exe MapleManager.exe

echo 'Success'