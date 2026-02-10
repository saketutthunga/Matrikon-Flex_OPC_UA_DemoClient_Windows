------------------------------------------------------------------------
Integrate mBedTLS with Flex R400.1 Visual Studio
------------------------------------------------------------------------
 
Download the latest mbedtls Library from below URL
https://tls.mbed.org/

In this example we use "mbedtls-2.3.0-apache" version.


Extract the Library "mbedtls-2.3.0-apache".

In the <Path where SDK is extracted>\Examples\ we can see that there is a folder named "Library" adn inside "Library" there will be folder called "mbedtls-2.3.0".
From the extracted Library "mbedtls-2.3.0-apache", copy only "include" and "library" folders and its content to the <Path where SDK is extracted>\Examples\Libraries\mbedtls-2.3.0\.

Now Open the example VS solution and we see that under "Library\mbedtls-2.3.0" we have "include" and "library".


Open "Libraries\mbedtls-2.3.0\include\mbedtls\config.h" and enable "#define MBEDTLS_PLATFORM_MEMORY" (line no. 112)


Right Click on project (in our example "mbedtls_and_multithreading") Properties -> C/C++ -> General -> Additional Include Directories -> click on Drop down -> <Edit..>
and make sure that "$(ProjectDir)\..\..\Libraries\mbedtls-2.3.0\include" path is included.


Open uasdk_custom_build_config.h and make sure that build macros UASDK_INCLUDE_SECURITY and UASDK_USE_MBEDTLS are set to 1.


Add the security related code in ServerExample.cpp. (in the given example code is already added!)


Build and Run the project, It will create pki folder in desired location. Try to connect from client, This may fail because of trust issue. 
Copy the client certificate to the "pki\DefaultApplicationGroup\trusted\certs" (from pki\DefaultApplicationGroup\rejected\certs) and restart the sever.


Note: Use the latest provided ua_security_mbedtls.c from opcua sdk package*

-------------------------------------------------------------------------