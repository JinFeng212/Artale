echo 'Auto Engine Build Start...'
echo 'Current Directory:' %cd%
cd ..
echo '===============Build auto engine so==============='
del "bin\nox_bin\AutoEngine\x86\libgstd.so"
del "bin\nox_bin\AutoEngine\armeabi-v7a\libgstd.so"
del "bin\nox_bin\libgstd_arm.so"
del "bin\nox_bin\libgstd_x86.so"