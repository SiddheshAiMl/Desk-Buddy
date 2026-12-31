$ErrorActionPreference='Stop'
$env:JAVA_HOME="C:\Program Files\Android\Android Studio\jbr"
$sdk="$HOME\AppData\Local\Android\Sdk"
$jar="$sdk\platforms\android-35\android.jar"
$tools="$sdk\build-tools\35.0.0"
$env:Path="$env:JAVA_HOME\bin;$tools;$env:Path"
Set-Location $PSScriptRoot
New-Item -ItemType Directory -Force build/classes | Out-Null
function Check-Result { if ($LASTEXITCODE -ne 0) {throw "Build failed ($LASTEXITCODE)"} }
javac -source 8 -target 8 -bootclasspath "$jar;$tools\core-lambda-stubs.jar" -d build/classes Main.java Bridge.java Dashboard.java
Check-Result
jar cf build/app.jar -C build/classes .
Check-Result
d8.bat --lib $jar --min-api 26 --output build build/app.jar
Check-Result
aapt.exe package -f -M AndroidManifest.xml -I $jar -F build/raw.apk
Check-Result
jar uf build/raw.apk -C build classes.dex
Check-Result
zipalign.exe -f 4 build/raw.apk build/aligned.apk
Check-Result
if (!(Test-Path build/debug.jks)){
 keytool -genkeypair -keystore build/debug.jks -storepass android -keypass android -alias debug -keyalg RSA -validity 3650 -dname "CN=Desk Buddy Debug"
 Check-Result
}
apksigner.bat sign --ks build/debug.jks --ks-pass pass:android --out build/DeskBuddy.apk build/aligned.apk
Check-Result
apksigner.bat verify build/DeskBuddy.apk
Check-Result
