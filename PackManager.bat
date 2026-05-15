echo '----------------< Patching Exefile start >----------------'

echo "Packing Executable file, Please wait a minute..."
echo '-----------------------------------------------------------'

echo 'Current Directory:' %cd%
cd ../Packer/Themida
echo 'Current Directory:' %cd%

echo ***********======== Packing ManagerUI.exe  ==========********

themida /protect standard.tmd /inputfile ../../bin/ManagerUI.exe /shareconsole

echo 'Success'