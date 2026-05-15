echo "Delete origin zip file"
echo 'Current Directory:' %cd%
del "../bin/src.zip"
echo Compressing (Mpro.exe, Mpro.vmp, Mpro.map) to src.zip
"C:\Program Files\WinRAR\WinRAR.exe" a -o+ -ep -afzip "../bin/src.zip"  "../bin/Mpro.exe" "../bin/Mpro.vmp" "../bin/Mpro.map"
echo Compressing finished, please upload file to 'http://106.15.66.235:8760/pack'
