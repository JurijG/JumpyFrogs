//// Copyright Epic Games, Inc. All Rights Reserved.

//using UnrealBuildTool;

//public class FirebaseWrapper : ModuleRules
//{
//	public FirebaseWrapper(ReadOnlyTargetRules Target) : base(Target)
//	{
//		PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

//		PublicIncludePaths.AddRange(
//			new string[] {
//				// ... add public include paths required here ...
//			}
//			);


//		PrivateIncludePaths.AddRange(
//			new string[] {
//				// ... add other private include paths required here ...
//			}
//			);


//		PublicDependencyModuleNames.AddRange(
//			new string[]
//			{
//				"Core",
//				// ... add other public dependencies that you statically link with here ...
//			}
//			);


//		PrivateDependencyModuleNames.AddRange(
//			new string[]
//			{
//				"CoreUObject",
//				"Engine",
//				"Slate",
//				"SlateCore",
//				// ... add private dependencies that you statically link with here ...	
//			}
//			);


//		DynamicallyLoadedModuleNames.AddRange(
//			new string[]
//			{
//				// ... add any modules that your module loads dynamically here ...
//			}
//			);
//	}
//}

using UnrealBuildTool;
using System.IO;

public class FirebaseWrapper : ModuleRules
{
    public FirebaseWrapper(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        // Path to your extracted Firebase C++ SDK
        string ThirdPartyPath = Path.GetFullPath(
            Path.Combine(ModuleDirectory, "../../ThirdParty/FirebaseSDK")
        );

        //// IMPORTANT: include root must contain "firebase/"
        string FirebaseIncludePath = Path.Combine(ThirdPartyPath, "include");

        if (Directory.Exists(FirebaseIncludePath))
        {
            PublicSystemIncludePaths.Add(FirebaseIncludePath);
        }
        //PublicSystemIncludePaths.Add(FirebaseIncludePath);

        //if (Directory.Exists(ThirdPartyPath))
        //{
        //    foreach (string File in Directory.GetFiles(ThirdPartyPath, "*", SearchOption.AllDirectories))
        //    {
        //        PublicAdditionalShadowFiles.Add(File);
        //    }
        //}


        //Target.bOverrideBuildEnvironment = true;

        // Core Unreal modules
        PublicDependencyModuleNames.AddRange(
            new string[]
            {
                "Core",
                "CoreUObject",
                "Engine"
            }
        );
        //PublicIncludePaths.AddRange(
        //   new string[] {
        //      Path.Combine(ModuleDirectory, "include")
        // });

        // Windows-specific definitions
        if (Target.Platform == UnrealTargetPlatform.Win64)
        {
            // PublicDefinitions.Add("INTERNAL_EXPERIMENTAL=0");
            // PublicDefinitions.Add("INTERNAL_EXPERIMENTAL=0");


            string FirebaseLibPath = Path.Combine(
                ThirdPartyPath,
                "libs",
                "windows",
                "VS2022", //"VS2019",
                "MD",
                "x64",
                "Release"
            );


            PublicAdditionalLibraries.Add(Path.Combine(FirebaseLibPath, "flatbuffers.lib"));
            PublicAdditionalLibraries.Add(Path.Combine(FirebaseLibPath, "firebase_app.lib"));
            PublicAdditionalLibraries.Add(Path.Combine(FirebaseLibPath, "firebase_analytics.lib"));
            PublicAdditionalLibraries.Add(Path.Combine(FirebaseLibPath, "zlibstatic.lib"));
            //bUseStaticCRT = false;

            //PublicSystemLibraries.Add("zlibstatic.lib");
            //PublicDependencyModuleNames.Add("zlib");
            //PublicSystemLibraries.Add("zlib.lib");

            //PublicAdditionalLibraries.Add(Path.Combine(ModuleDirectory, "firebase_app.lib"));


            //if (Target.Platform == UnrealTargetPlatform.Win64)
            //{
            //    PublicSystemLibraries.AddRange(new string[]
            //    {
            //        "Crypt32",
            //        "Secur32",
            //        "Ws2_32",
            //        "Winhttp",
            //        "Bcrypt",
            //        "Advapi32"
            //    });
            //}

            //PublicSystemLibraries.Add(Path.Combine("crypt32.lib"));
            PublicSystemLibraries.Add("crypt32.lib");


            //PublicSystemLibraries.Add(Path.Combine("ws2_32.lib"));
            //PublicSystemLibraries.Add(Path.Combine("wldap32.lib"));

            //PublicSystemLibraries.Add(Path.Combine("userenv.lib"));
            //PublicSystemLibraries.Add(Path.Combine("iphlpapi.lib"));
            //PublicSystemLibraries.Add(Path.Combine("psapi.lib"));
            //PublicSystemLibraries.Add(Path.Combine("dbghelp.lib"));
            //PublicSystemLibraries.Add(Path.Combine("bcrypt.lib"));

            //PublicAdditionalLibraries.Add(Path.Combine(ModuleDirectory, "firebase_app.lib"));
            //PublicAdditionalLibraries.Add(
            //   Path.Combine(FirebaseLibPath, "firebase_analytics.lib"));
            //PublicAdditionalLibraries.Add(
            //   Path.Combine(FirebaseLibPath, "firebase_auth.lib"));
            // DO NOT link Firebase libs yet (we fix this later step-by-step)
        }
        if(Target.Platform == UnrealTargetPlatform.IOS)
        {

            string ProjectRoot = Path.GetFullPath(Path.Combine(ModuleDirectory, "../../../../"));
            string FBRoot = Path.Combine(ProjectRoot, "FB");

            string AppleSDKPath = Path.Combine(FBRoot, "FirebaseAnalytics");
            //PublicAdditionalFrameworks.Add(
            //    new Framework("FirebaseAnalytics", Path.Combine(AppleSDKPath, "FirebaseAnalytics.xcframework"))
            //);
            //PublicAdditionalFrameworks.Add(
            //    new Framework("GoogleAppMeasurement", Path.Combine(AppleSDKPath, "GoogleAppMeasurement.xcframework"))
            //);
            // Add iOS Firebase libraries/frameworks here.
            void AddFirebaseFramework(string Name)
            {
                string FrameworkPath = Path.Combine(AppleSDKPath, Name + ".xcframework");
                if (Directory.Exists(FrameworkPath))
                {
                    PublicAdditionalFrameworks.Add(new Framework(Name, FrameworkPath));
                }
                else
                {
                    throw new BuildException("Missing Firebase framework: " + FrameworkPath);
                }
            }
            AddFirebaseFramework("FBLPromises");
            AddFirebaseFramework("FirebaseAnalytics");
            AddFirebaseFramework("FirebaseCore");
            AddFirebaseFramework("FirebaseCoreInternal");
            AddFirebaseFramework("FirebaseInstallations");
            AddFirebaseFramework("GoogleAdsOnDeviceConversion");
            AddFirebaseFramework("GoogleAppMeasurement");
            AddFirebaseFramework("GoogleAppMeasurementIdentitySupport");
            AddFirebaseFramework("GoogleUtilities");
            AddFirebaseFramework("nanopb");


            string FirebaseLibPath = Path.Combine(
                ThirdPartyPath,
                "libs",
                "ios",
                "device-arm64"
            );

            //PublicAdditionalLibraries.Add(Path.Combine(FirebaseLibPath, "flatbuffers.lib"));
            PublicAdditionalLibraries.Add(Path.Combine(FirebaseLibPath, "libfirebase_app.a"));
            PublicAdditionalLibraries.Add(Path.Combine(FirebaseLibPath, "libfirebase_analytics.a"));
            //PublicAdditionalLibraries.Add(Path.Combine(FirebaseLibPath, "zlibstatic.lib"));

            //PublicAdditionalLibraries.Add(Path.Combine(FirebaseLibPath, "flatbuffers.lib"));
            //PublicAdditionalLibraries.Add(Path.Combine(FirebaseLibPath, "firebase_app.lib"));
            //PublicAdditionalLibraries.Add(Path.Combine(FirebaseLibPath, "firebase_analytics.lib"));
            //PublicAdditionalLibraries.Add(Path.Combine(FirebaseLibPath, "zlibstatic.lib"));

            PublicFrameworks.AddRange(new string[]
            {
                "Foundation",
                "UIKit",
                "Security",
                "SystemConfiguration",
                "StoreKit",
                "AdSupport",
                "AppTrackingTransparency"
            });

            PublicSystemLibraries.AddRange(new string[]
            {
                "c++",
                "z",
                "sqlite3"
            });
        }
    }
}
