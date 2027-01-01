$ErrorActionPreference='Stop'
# Prefer Android Studio's JDK and SDK. Otherwise use JAVA_HOME and ANDROID_HOME.
$studio="C:\Program Files\Android\Android Studio\jbr"
if (Test-Path "$studio\bin\javac.exe") {$env:JAVA_HOME=$studio}
elseif (!$env:JAVA_HOME -or !(Test-Path "$env:JAVA_HOME\bin\javac.exe")) {throw 'Install Android Studio or set JAVA_HOME to a JDK.'}
$sdk="$HOME\AppData\Local\Android\Sdk"
if (!(Test-Path "$sdk\platforms\android-35\android.jar") -and $env:ANDROID_HOME) {$sdk=$env:ANDROID_HOME}
if (!(Test-Path "$sdk\platforms\android-35\android.jar")) {throw 'Install Android platform 35 or set ANDROID_HOME.'}
$jar="$sdk\platforms\android-35\android.jar"
$tools="$sdk\build-tools\35.0.0"
$env:Path="$env:JAVA_HOME\bin;$tools;$env:Path"
Set-Location $PSScriptRoot
New-Item -ItemType Directory -Force build/classes,build/assets,build/generated | Out-Null
function Check-Result { if ($LASTEXITCODE -ne 0) {throw "Build failed ($LASTEXITCODE)"} }
$html=Get-Content ../firmware/DeskBuddy/page.h -Raw
$html.Substring($html.IndexOf('<!doctype'),$html.IndexOf('</html>')+7-$html.IndexOf('<!doctype')) | Set-Content -Encoding utf8NoBOM build/assets/index.html
aapt.exe package -f -M AndroidManifest.xml -S res -A build/assets -I $jar -J build/generated -m -F build/raw.apk
Check-Result
javac -encoding UTF-8 -source 8 -target 8 -bootclasspath "$jar;$tools\core-lambda-stubs.jar" -d build/classes Main.java Bridge.java Dashboard.java Weather.java Widgets.java build/generated/local/deskbuddy/R.java
Check-Result
jar cf build/app.jar -C build/classes .
Check-Result
d8.bat --lib $jar --min-api 26 --output build build/app.jar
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
