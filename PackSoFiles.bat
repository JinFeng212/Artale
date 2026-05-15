echo '----------------< Patching So files start >----------------'
echo 'Current Directory:' %cd%
cd ..
echo 'Copy Upx to AutoEngine'
"Packer\upx.exe" "bin\nox_bin\AutoEngine\armeabi-v7a\libpnet.so"
ping -n 1 127.0.0.1 >nul
echo 'Engine Lib file Packing Completed' %cd%