//#include <gtest/gtest.h>
//
//#include <Tests/Common.h>
//
//#include <RHI/RHI/IRenderHardware.h>
//
//#include <VKRHI/RHI/VKRenderHardware.h>
//#include <DX12RHI/RHI/DX12RenderHardware.h>
//
//#include <RHI/IInstance.h>
//#include <RHI/IDevice.h>
//
//#include <RHI/ISwapChain.h>
//#include <RHI/IQueue.h>
//
//#include <RHI/Resources/IImage.h>
//
//template <typename T>
//class RHITest : public testing::Test {};
//
//using TestTypes = ::testing::Types<VKRenderHardware, DX12RenderHardware>;
//
//TYPED_TEST_SUITE(RHITest, TestTypes);
//
//TYPED_TEST(RHITest, InstanceTest)
//{
//	IRenderHardware* rhi = new TypeParam();
//
//	IInstance* instance = rhi->CreateInstance();
//	rhi->DestroyInstance(instance);
//
//	delete rhi;
//}
//
//TYPED_TEST(RHITest, DeviceTest)
//{
//	IRenderHardware* rhi = new TypeParam();
//
//	IInstance* instance = rhi->CreateInstance();
//
//	IDevice* device = rhi->CreateDevice(instance);
//	rhi->DestroyDevice(device);
//
//	rhi->DestroyInstance(instance);
//
//	delete rhi;
//}
//
//TYPED_TEST(RHITest, SwapChainTest)
//{
//	IRenderHardware* rhi = new TypeParam();
//
//	IInstance* instance = rhi->CreateInstance();
//
//	IDevice* device = rhi->CreateDevice(instance);
//
//	//const ISwapChain::Description swapChainDesc{
//	//	.width = 1920ul,
//	//	.height = 1080ul,
//	//	.instance = nullptr,
//	//	.hwnd = nullptr
//	//};
//
//	//ISwapChain* swapChain = rhi->CreateSwapChain(instance, device, swapChainDesc);
//	//swapChain->DestroySwapChain(instance, device);
//
//	rhi->DestroyDevice(device);
//
//	rhi->DestroyInstance(instance);
//
//	delete rhi;
//}
//
////TYPED_TEST(RHITest, SwapChainTest)
////{
////	IRenderHardware* rhi = new TypeParam();
////
////	IInstance* instance = rhi->CreateInstance();
////
////	IDevice* device = rhi->CreateDevice(instance);
////
////	
////
////	rhi->DestroyDevice(device);
////
////	rhi->DestroyInstance(instance);
////
////	delete rhi;
////}