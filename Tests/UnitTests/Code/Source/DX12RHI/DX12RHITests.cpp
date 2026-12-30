#include <gtest/gtest.h>

#include <Tests/Common.h>

#include <DX12RHI/DX12Instance.h>
#include <DX12RHI/DX12Device.h>
#include <DX12RHI/DX12SwapChain.h>
#include <DX12RHI/DX12Pipeline.h>
#include <DX12RHI/Allocators/DX12CommandAllocator.h>
#include <DX12RHI/DX12CommandBuffer.h>
#include <DX12RHI/Resources/DX12Image.h>
#include <DX12RHI/Resources/DX12ImageView.h>
#include <DX12RHI/Resources/DX12Buffer.h>
#include <DX12RHI/Resources/DX12BufferView.h>
#include <DX12RHI/Resources/Dx12Sampler.h>
#include <DX12RHI/DX12ShaderModule.h>
#include <DX12RHI/DX12Queue.h>
#include <DX12RHI/Allocators/DX12DescriptorAllocator.h>
#include <DX12RHI/DX12BindingGroup.h>

class DX12RHITest : public testing::Test {};

TEST(DX12RHITest, InstanceTest)
{
	DX12Instance instance;
	instance.CreateInstance();
	instance.DestroyInstance();
}

TEST(DX12RHITest, DeviceTest)
{
	DX12Instance instance;
	instance.CreateInstance();

	DX12Device device;
	device.CreateDevice(&instance);
	device.DestroyDevice();

	instance.DestroyInstance();
}

TEST(DX12RHITest, SwapChainTest)
{
	DX12Instance instance;
	instance.CreateInstance();

	Window window;
	window.KooriCreateWindow(1920, 1080, "DX12 Window");

	DX12Device device;
	device.CreateDevice(&instance);

	DX12Queue graphicsQueue;
	graphicsQueue.CreateQueue(&device, IQueue::Type::QUEUE_TYPE_GRAPHICS);

	DX12SwapChain swapChain;
	const ISwapChain::Description scDesc{
		.width = window.GetWidth(),
		.height = window.GetHeight(),
		.instance = GetModuleHandle(NULL),
		.hwnd = window.GetHandle()
	};
	swapChain.CreateSwapChain(&instance, &device, scDesc);
	swapChain.DestroySwapChain(&instance, &device);

	device.DestroyDevice();
	instance.DestroyInstance();

	window.KooriDestroyWindow();
}

TEST(DX12RHITest, PipelineTest)
{
	DX12Instance instance;
	instance.CreateInstance();

	DX12Device device;
	device.CreateDevice(&instance);

	DX12ShaderModule vertSM;
	vertSM.CreateShaderModule(&device, IShaderModule::GetShaderData("Assets/Shaders/Unlit/DX12/Unlit_VERT.cso"));

	DX12ShaderModule pixSM;
	pixSM.CreateShaderModule(&device, IShaderModule::GetShaderData("Assets/Shaders/Unlit/DX12/Unlit_PIX.cso"));

	DX12Pipeline pipeline;
	const IPipeline::GraphicsDescription gPipeline{
		.bindingGroups = {
			{
				.bindings = {
					{
						.count = 1u,
						.type = IPipeline::BindingType::HOUNOU_BINDING_TYPE_UNIFORM_BUFFER,
						.shaderStage = IPipeline::ShaderStage::HOUNOU_SHADER_STAGE_VERTEX
					}
				}
			},
			{
				.bindings = {
					{
						.count = 1u,
						.type = IPipeline::BindingType::HOUNOU_BINDING_TYPE_TEXTURE_SRV,
						.shaderStage = IPipeline::ShaderStage::HOUNOU_SHADER_STAGE_FRAGMENT
					},
					{
						.count = 1u,
						.type = IPipeline::BindingType::HOUNOU_BINDING_TYPE_TEXTURE_SRV,
						.shaderStage = IPipeline::ShaderStage::HOUNOU_SHADER_STAGE_FRAGMENT
					},
					{
						.count = 1u,
						.type = IPipeline::BindingType::HOUNOU_BINDING_TYPE_SAMPLER,
						.shaderStage = IPipeline::ShaderStage::HOUNOU_SHADER_STAGE_FRAGMENT
					},
				}
			}
		},
		.vertexShader = {
			.shader = &vertSM
		},
		.fragmentShader = {
			.shader = &pixSM
		}
	};

	pipeline.CreatePipeline(&device, gPipeline);
	pipeline.DestroyPipeline(&device);

	pixSM.DestroyShaderModule(&device);
	vertSM.DestroyShaderModule(&device);

	device.DestroyDevice();
	instance.DestroyInstance();
}

TEST(DX12RHITest, CommandAllocatorTest)
{
	DX12Instance instance;
	instance.CreateInstance();

	DX12Device device;
	device.CreateDevice(&instance);

	DX12CommandAllocator cmdAlloc;
	cmdAlloc.CreateCommandAllocator(&device);

	ICommandBuffer* cmdBuffer = cmdAlloc.AllocateCommandBuffer(&device);
	cmdAlloc.FreeCommandBuffer(&device, cmdBuffer);

	cmdAlloc.DestroyCommandAllocator(&device);

	device.DestroyDevice();
	instance.DestroyInstance();
}

TEST(DX12RHITest, Mesh)
{
	std::vector<Vertex> vertices{};
	std::vector<uint16_t> indices{};

	tobj_scene_f scene;
	tobj_load_config cfg = tobj_default_config();
	tobj_diag diag = { 0 };

	if (tobj_load_obj_from_file_f(&scene, "Assets/Meshes/Knight.obj", &cfg, &diag) == TOBJ_OK)
	{
		for (size_t shape = 0; shape < scene.num_shapes; ++shape)
		{
			const tobj_mesh_f* mesh = &scene.shapes[shape].mesh;

			for (size_t i = 0; i < mesh->num_indices; ++i)
			{
				tobj_index idx = mesh->indices[i];

				const Vertex v{
					.position = { scene.attrib.vertices.ptr[3 * idx.vertex_index + 0], scene.attrib.vertices.ptr[3 * idx.vertex_index + 3], scene.attrib.vertices.ptr[3 * idx.vertex_index + 2] },
					.normal = { scene.attrib.normals.ptr[3 * idx.normal_index + 0], scene.attrib.normals.ptr[3 * idx.normal_index + 1], scene.attrib.normals.ptr[3 * idx.normal_index + 2] },
					.textCoords = { scene.attrib.texcoords.ptr[2 * idx.texcoord_index + 0], scene.attrib.texcoords.ptr[2 * idx.texcoord_index + 1] }
				};

				vertices.push_back(v);
				indices.push_back(static_cast<uint16_t>(indices.size()));
			}
		}
	}

	DX12Instance instance;
	instance.CreateInstance();

	DX12Device device;
	device.CreateDevice(&instance);

	const IBuffer::Description vertexDesc{
		.usage = IBuffer::Usage::USAGE_VERTEX_BUFFER,
		.size = sizeof(Vertex) * vertices.size(),
		.stride = sizeof(Vertex),
		.data = vertices.data()
	};

	DX12Buffer vertexBuffer;
	vertexBuffer.CreateBuffer(&device, vertexDesc);
	vertexBuffer.SetName(&device, "Knight Vertex Buffer");
	vertexBuffer.DestroyBuffer(&device);

	const IBuffer::Description indexDesc{
		.usage = IBuffer::Usage::USAGE_INDEX_BUFFER,
		.size = sizeof(uint16_t) * indices.size(),
		.stride = sizeof(uint16_t),
		.data = indices.data()
	};

	DX12Buffer indexBuffer;
	indexBuffer.CreateBuffer(&device, indexDesc);
	indexBuffer.SetName(&device, "Knight Index Buffer");
	indexBuffer.DestroyBuffer(&device);

	device.DestroyDevice();
	instance.DestroyInstance();
}

TEST(DX12RHITest, Texture)
{
	int width, height, channels;
	unsigned char* data = stbi_load("Assets/Textures/Knight.png", &width, &height, &channels, STBI_rgb_alpha);

	if (!data) return;

	DX12Instance instance;
	instance.CreateInstance();

	DX12Device device;
	device.CreateDevice(&instance);

	DX12Queue graphicsQueue;
	graphicsQueue.CreateQueue(&device, IQueue::Type::QUEUE_TYPE_GRAPHICS);

	DX12CommandAllocator cmdAlloc;
	cmdAlloc.CreateCommandAllocator(&device);

	ICommandBuffer* cmdBuffer = cmdAlloc.AllocateCommandBuffer(&device);

	const IImage::Description imgDesc{
		.width = static_cast<uint32_t>(width),
		.height = static_cast<uint32_t>(height),
		.channelCount = static_cast<uint8_t>(channels),
		.format = IImage::Format::HONOU_FORMAT_R8G8B8A8_UNORM,
		.usage = IImage::Usage((uint64_t)IImage::Usage::HOUNOU_USAGE_COLOR_ATTACHMENT | (uint64_t)IImage::Usage::HOUNOU_USAGE_SAMPLED | (uint64_t)IImage::Usage::HOUNOU_USAGE_TRANSFER_DST)
	};

	DX12Image texture;
	texture.CreateImage(&device, imgDesc);

	const IBuffer::Description stagingDesc{
		.usage = IBuffer::Usage::USAGE_TRANSFER_SRC,
		.size = static_cast<size_t>(width * height * 4),
		.data = data
	};

	DX12Buffer stagingBuffer;
	stagingBuffer.CreateBuffer(&device, stagingDesc);

	cmdBuffer->Open();

	const ICommandBuffer::MemoryBarrierInfo info{
		.oldLayout = ICommandBuffer::Layout::UNDEFINED,
		.newLayout = ICommandBuffer::Layout::TRANSFER_DST,

		.syncDest{
			.stages = ICommandBuffer::PipelineStage::TRANSFER,
			.access = ICommandBuffer::Access::TRANSFER_WRITE
		}
	};

	cmdBuffer->AddMemoryBarrier(&texture, info);

	cmdBuffer->Copy(&texture, &stagingBuffer);

	const ICommandBuffer::MemoryBarrierInfo info2{
		.oldLayout = ICommandBuffer::Layout::TRANSFER_DST,
		.newLayout = ICommandBuffer::Layout::SHADER_READ,

		.syncSource{
			.stages = ICommandBuffer::PipelineStage::TRANSFER,
			.access = ICommandBuffer::Access::TRANSFER_WRITE
		},

		.syncDest{
			.stages = ICommandBuffer::PipelineStage::FRAGMENT_SHADER,
			.access = ICommandBuffer::Access::SHADER_READ
		}
	};

	cmdBuffer->AddMemoryBarrier(&texture, info2);

	cmdBuffer->Close();

	ICommandBuffer* submitCmdBuffers[] = { cmdBuffer };
	device.GetGraphicsQueue()->SubmitCommandBuffer(submitCmdBuffers, {}, {});

	device.GetGraphicsQueue()->WaitIdle();

	stagingBuffer.DestroyBuffer(&device);

	texture.DestroyImage(&device);

	stbi_image_free(data);

	cmdAlloc.FreeCommandBuffer(&device, cmdBuffer);

	cmdAlloc.DestroyCommandAllocator(&device);

	device.DestroyDevice();
	instance.DestroyInstance();
}

void LoadAndUploadTextureDX12(IDevice* _device, IQueue* _queue, ICommandBuffer* _cmdBuffer, IImage* _texture, const char* _path)
{
	int width, height, channels;
	unsigned char* data = stbi_load(_path, &width, &height, &channels, STBI_rgb_alpha);

	if (!data) return;

	const IImage::Description imgDesc{
		.width = static_cast<uint32_t>(width),
		.height = static_cast<uint32_t>(height),
		.channelCount = static_cast<uint8_t>(channels),
		.format = IImage::Format::HONOU_FORMAT_R8G8B8A8_UNORM,
		.usage = IImage::Usage((uint64_t)IImage::Usage::HOUNOU_USAGE_COLOR_ATTACHMENT | (uint64_t)IImage::Usage::HOUNOU_USAGE_SAMPLED | (uint64_t)IImage::Usage::HOUNOU_USAGE_TRANSFER_DST)
	};

	_texture->CreateImage(_device, imgDesc);

	const IBuffer::Description stagingDesc{
		.usage = IBuffer::Usage::USAGE_TRANSFER_SRC,
		.size = static_cast<size_t>(width * height * 4),
		.data = data
	};

	DX12Buffer stagingBuffer;
	stagingBuffer.CreateBuffer(_device, stagingDesc);

	_cmdBuffer->Open();

	const ICommandBuffer::MemoryBarrierInfo infoIm{
		.oldLayout = ICommandBuffer::Layout::UNDEFINED,
		.newLayout = ICommandBuffer::Layout::TRANSFER_DST,

		.syncDest{
			.stages = ICommandBuffer::PipelineStage::TRANSFER,
			.access = ICommandBuffer::Access::TRANSFER_WRITE
		}
	};

	_cmdBuffer->AddMemoryBarrier(_texture, infoIm);

	_cmdBuffer->Copy(_texture, &stagingBuffer);

	const ICommandBuffer::MemoryBarrierInfo infoIm2{
		.oldLayout = ICommandBuffer::Layout::TRANSFER_DST,
		.newLayout = ICommandBuffer::Layout::SHADER_READ,

		.syncSource{
			.stages = ICommandBuffer::PipelineStage::TRANSFER,
			.access = ICommandBuffer::Access::TRANSFER_WRITE
		},

		.syncDest{
			.stages = ICommandBuffer::PipelineStage::FRAGMENT_SHADER,
			.access = ICommandBuffer::Access::SHADER_READ
		}
	};

	_cmdBuffer->AddMemoryBarrier(_texture, infoIm2);

	_cmdBuffer->Close();

	ICommandBuffer* submitCmdBuffers[] = { _cmdBuffer };
	_queue->SubmitCommandBuffer(submitCmdBuffers, {}, {});

	_queue->WaitIdle();

	stagingBuffer.DestroyBuffer(_device);

	stbi_image_free(data);
}

TEST(DX12RHITest, GraphicsRenderLoop)
{
	bool windowResized = false;
	Window window;
	window.KooriCreateWindow(1920, 1080, "DX12 Window");
	window.SetResizeCallback(
		[&](uint32_t _width, uint32_t _height)
		{
			static_cast<void>(_width);
			static_cast<void>(_height);
			windowResized = true;
		}
	);

	// Instance
	DX12Instance instance;
	instance.CreateInstance();

	// Device
	DX12Device device;
	device.CreateDevice(&instance);

	// Queue
	DX12Queue graphicsQueue;
	graphicsQueue.CreateQueue(&device, IQueue::Type::QUEUE_TYPE_GRAPHICS);

	// Commands
	DX12CommandAllocator cmdAlloc;
	cmdAlloc.CreateCommandAllocator(&device);

	std::vector<ICommandBuffer*> cmdBuffers = cmdAlloc.AllocateCommandBuffers(&device, ISwapChain::MAX_FRAMES_IN_FLIGHT + 1);

	ISwapChain::Description scDesc{
		.width = window.GetWidth(),
		.height = window.GetHeight(),
		.hwnd = window.GetHandle()
	};

	// SwapChain
	DX12SwapChain swapChain;
	swapChain.CreateSwapChain(&instance, &device, scDesc);

	DX12Image depthBuffer;
	IImage::Description depth{
		.width = window.GetWidth(),
		.height = window.GetHeight(),
		.channelCount = 4,
		.format = IImage::Format::HOUNOU_FORMAT_D32_FLOAT_S8_UINT,
		.usage = IImage::Usage((uint64_t)IImage::Usage::HOUNOU_USAGE_DEPTH_STENCIL_ATTACHMENT)
	};

	depthBuffer.CreateImage(&device, depth);

	Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> scRTVHeap{};
	Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> sdepthRTVHeap{};
	{
		// SwapChain images
		{
			const D3D12_DESCRIPTOR_HEAP_DESC descriptorDesc{
				.Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV,
				.NumDescriptors = ISwapChain::MAX_FRAMES_IN_FLIGHT,
				.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_NONE,
				.NodeMask = 0,
			};

			device.GetRaw()->CreateDescriptorHeap(&descriptorDesc, IID_PPV_ARGS(&scRTVHeap));

			D3D12_CPU_DESCRIPTOR_HANDLE rtvHandle = scRTVHeap->GetCPUDescriptorHandleForHeapStart();
			const UINT rtvOffset = device.GetRaw()->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);

			for (uint32_t i = 0; i < ISwapChain::MAX_FRAMES_IN_FLIGHT; ++i)
			{
				device.GetRaw()->CreateRenderTargetView(swapChain.GetImage(i)->CastToDX12()->GetRaw(), nullptr, rtvHandle);
				rtvHandle.ptr += rtvOffset;
			}
		}

		// Depth
		{
			const D3D12_DESCRIPTOR_HEAP_DESC descriptorDesc{
				.Type = D3D12_DESCRIPTOR_HEAP_TYPE_DSV,
				.NumDescriptors = 1,
				.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_NONE,
				.NodeMask = 0,
			};

			device.GetRaw()->CreateDescriptorHeap(&descriptorDesc, IID_PPV_ARGS(&sdepthRTVHeap));
			device.GetRaw()->CreateDepthStencilView(depthBuffer.GetRaw(), nullptr, sdepthRTVHeap->GetCPUDescriptorHandleForHeapStart());
		}
	}

	DX12ShaderModule vertSM;
	vertSM.CreateShaderModule(&device, IShaderModule::GetShaderData("Assets/Shaders/Unlit/DX12/Unlit_VERT.cso"));

	DX12ShaderModule pixSM;
	pixSM.CreateShaderModule(&device, IShaderModule::GetShaderData("Assets/Shaders/Unlit/DX12/Unlit_PIX.cso"));

	DX12Pipeline pipeline;
	const IPipeline::GraphicsDescription gPipeline{
		.bindingGroups = {
			{
				.bindings = {
					{
						.count = 1u,
						.type = IPipeline::BindingType::HOUNOU_BINDING_TYPE_UNIFORM_BUFFER,
						.shaderStage = IPipeline::ShaderStage::HOUNOU_SHADER_STAGE_VERTEX
					}
				}
			},
			{
				.bindings = {
					{
						.count = 1u,
						.type = IPipeline::BindingType::HOUNOU_BINDING_TYPE_TEXTURE_SRV,
						.shaderStage = IPipeline::ShaderStage::HOUNOU_SHADER_STAGE_FRAGMENT
					},
					{
						.count = 1u,
						.type = IPipeline::BindingType::HOUNOU_BINDING_TYPE_TEXTURE_SRV,
						.shaderStage = IPipeline::ShaderStage::HOUNOU_SHADER_STAGE_FRAGMENT
					},
					{
						.count = 1u,
						.type = IPipeline::BindingType::HOUNOU_BINDING_TYPE_SAMPLER,
						.shaderStage = IPipeline::ShaderStage::HOUNOU_SHADER_STAGE_FRAGMENT
					},
				}
			}
		},
		.vertexShader = {
			.shader = &vertSM
		},
		.fragmentShader = {
			.shader = &pixSM
		}
	};
	pipeline.CreatePipeline(&device, gPipeline);

	pixSM.DestroyShaderModule(&device);
	vertSM.DestroyShaderModule(&device);

	tobj_scene_f scene;
	tobj_load_config config = tobj_default_config();
	tobj_diag diagnostic = { 0 };

	std::vector<Vertex> vertices{};
	std::vector<uint16_t> indices{};

	if (tobj_load_obj_from_file_f(&scene, "Assets/Meshes/DamagedHelmet.obj", &config, &diagnostic) == TOBJ_OK)
	{
		for (size_t shape = 0; shape < scene.num_shapes; ++shape)
		{
			const tobj_mesh_f* mesh = &scene.shapes[shape].mesh;

			for (size_t i = 0; i < mesh->num_indices; ++i)
			{
				tobj_index idx = mesh->indices[i];

				const Vertex v{
					.position = { scene.attrib.vertices.ptr[3 * idx.vertex_index + 0], scene.attrib.vertices.ptr[3 * idx.vertex_index + 1], scene.attrib.vertices.ptr[3 * idx.vertex_index + 2] },
					.normal = { scene.attrib.normals.ptr[3 * idx.normal_index + 0], scene.attrib.normals.ptr[3 * idx.normal_index + 1], scene.attrib.normals.ptr[3 * idx.normal_index + 2] },
					.textCoords = { scene.attrib.texcoords.ptr[2 * idx.texcoord_index + 0], scene.attrib.texcoords.ptr[2 * idx.texcoord_index + 1] }
				};

				vertices.push_back(v);
				indices.push_back(static_cast<uint16_t>(indices.size()));
			}
		}
	}

	const IBuffer::Description vertexDesc{
		.usage = IBuffer::Usage::USAGE_VERTEX_BUFFER,
		.size = sizeof(Vertex) * vertices.size(),
		.stride = sizeof(Vertex),
		.data = vertices.data()
	};

	DX12Buffer vertexBuffer;
	vertexBuffer.CreateBuffer(&device, vertexDesc);
	vertexBuffer.SetName(&device, "Knight Vertex Buffer");

	const IBuffer::Description indexDesc{
		.usage = IBuffer::Usage::USAGE_INDEX_BUFFER,
		.size = sizeof(uint16_t) * indices.size(),
		.data = indices.data()
	};

	DX12Buffer indexBuffer;
	indexBuffer.CreateBuffer(&device, indexDesc);
	indexBuffer.SetName(&device, "Knight Index Buffer");

	stbi_set_flip_vertically_on_load(true);

	DX12Image albedoTexture;
	LoadAndUploadTextureDX12(&device, &graphicsQueue, cmdBuffers[ISwapChain::MAX_FRAMES_IN_FLIGHT], &albedoTexture, "Assets/Textures/DamagedHelmet/Default_albedo.jpg");

	DX12Image emissiveTexture;
	LoadAndUploadTextureDX12(&device, &graphicsQueue, cmdBuffers[ISwapChain::MAX_FRAMES_IN_FLIGHT], &emissiveTexture, "Assets/Textures/DamagedHelmet/Default_emissive.jpg");

	DX12ImageView albedoView;
	albedoView.CreateImageView(&device, &albedoTexture);

	DX12ImageView emissiveView;
	emissiveView.CreateImageView(&device, &emissiveTexture);

	DX12Sampler sampler;
	sampler.CreateSampler(&device, {});

	struct
	{
		Matrix4f view;
		Matrix4f projection;
		Matrix4f viewProjection;
		Vector4f cameraPosition;
	} cameraUBO;

	cameraUBO.view = cameraUBO.projection = cameraUBO.viewProjection = Matrix4f::Identity;
	cameraUBO.cameraPosition = Vector4f::Zero;

	const IBuffer::Description uniformDesc{
		.usage = IBuffer::Usage::USAGE_UNIFORM_BUFFER,
		.size = (sizeof(cameraUBO) + 255) & ~255,
		.stride = 0u,
		.data = &cameraUBO
	};

	DX12Buffer uniformBuffer;
	uniformBuffer.CreateBuffer(&device, uniformDesc);
	uniformBuffer.SetName(&device, "Camera UBO");

	DX12BufferView UBOView;
	UBOView.CreateBufferView(&device, &uniformBuffer);

	DX12DescriptorAllocator descriptorAllocator{};
	descriptorAllocator.CreateDescriptorAllocator(&device);

	IBindingGroup* uniformDescriptor = descriptorAllocator.AllocateDescriptor(&device, &pipeline, 1);
	uniformDescriptor->Update(&device, &UBOView, 0);

	IBindingGroup* descriptor = descriptorAllocator.AllocateDescriptor(&device, &pipeline, 2);
	descriptor->Update(&device, &albedoView, 0);
	descriptor->Update(&device, &emissiveView, 1);
	descriptor->Update(&device, &sampler, 2);

	uint32_t frameIndex = 0;

	float rotation = 0.f;

	auto lastTime = std::chrono::high_resolution_clock::now();
	while (!window.WindowShouldClose())
	{
		auto currentTime = std::chrono::high_resolution_clock::now();
		float dt = std::chrono::duration<float>(currentTime - lastTime).count();
		lastTime = currentTime;

		swapChain.Acquire(&device, frameIndex);

		ICommandBuffer* cCmdBuffer = cmdBuffers[frameIndex];

		cCmdBuffer->Open();

		cCmdBuffer->AddLabel("Render Frame", { 0.0, 1.0, 0.0, 1.0 });

		const ICommandBuffer::MemoryBarrierInfo barrierInfo{
			.oldLayout = ICommandBuffer::Layout::UNDEFINED,
			.newLayout = ICommandBuffer::Layout::COLOR_OPTIMAL,

			.syncSource{
				.stages = ICommandBuffer::PipelineStage::COLOR_ATTACHMENT,
				.access = ICommandBuffer::Access::NONE
			},

			.syncDest{
				.stages = ICommandBuffer::PipelineStage::COLOR_ATTACHMENT,
				.access = (ICommandBuffer::Access)((uint64_t)ICommandBuffer::Access::COLOR_ATTACHMENT_READ | (uint64_t)ICommandBuffer::Access::COLOR_ATTACHMENT_WRITE)
			}
		};

		cCmdBuffer->AddMemoryBarrier(swapChain.GetCurrentImage(), barrierInfo);

		const ICommandBuffer::MemoryBarrierInfo infoDepth{
			.oldLayout = ICommandBuffer::Layout::UNDEFINED,
			.newLayout = ICommandBuffer::Layout::DEPTH_STENCIL_OPTIMAL,

			.syncSource{
				.stages = ICommandBuffer::PipelineStage::EARLY_FRAGMENT_TEST,
				.access = ICommandBuffer::Access::DEPTH_STENCIL_ATTACHMENT_WRITE
			},

			.syncDest{
				.stages = ICommandBuffer::PipelineStage::LATE_FRAGMENT_TEST,
				.access = ICommandBuffer::Access::DEPTH_STENCIL_ATTACHMENT_WRITE
			}
		};

		cCmdBuffer->AddMemoryBarrier(&depthBuffer, infoDepth);

		cCmdBuffer->AddLabel("Pipeline", { 0.0, 0.0, 1.0, 1.0 });

		D3D12_CPU_DESCRIPTOR_HANDLE scImageHandle = scRTVHeap->GetCPUDescriptorHandleForHeapStart();
		const UINT rtvOffset = device.GetRaw()->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
		scImageHandle.ptr += rtvOffset * frameIndex;

		D3D12_CPU_DESCRIPTOR_HANDLE depthHandle = sdepthRTVHeap->GetCPUDescriptorHandleForHeapStart();

		//cCmdBuffer->BeginRendering(&scImageHandle, &depthHandle, window.GetWidth(), window.GetHeight());
		{
			float clearColor[] = { 0.0f, 0.0f, 0.2f, 1.0f };

			D3D12_CPU_DESCRIPTOR_HANDLE rtv = scImageHandle;
			D3D12_CPU_DESCRIPTOR_HANDLE dsv = depthHandle;

			cCmdBuffer->CastToDX12()->GetRaw()->OMSetRenderTargets(1, &rtv, FALSE, &dsv);
			cCmdBuffer->CastToDX12()->GetRaw()->ClearRenderTargetView(rtv, clearColor, 0, nullptr);
			cCmdBuffer->CastToDX12()->GetRaw()->ClearDepthStencilView(dsv, D3D12_CLEAR_FLAG_DEPTH, 1.0f, 0, 0, nullptr);
		}

		cCmdBuffer->SetViewport(window.GetWidth(), window.GetHeight());

		cCmdBuffer->SetScissor(window.GetWidth(), window.GetHeight());

		cCmdBuffer->BindPipeline(&pipeline);

		cCmdBuffer->BindVertexBuffer(&vertexBuffer);

		cCmdBuffer->BindIndexBuffer(&indexBuffer);

		Matrix4f M;
		Matrix4f VP;

		struct
		{
			Matrix4f Model;
		} constants;

		cameraUBO.view = VP.ViewMatrix(Vector3f(0.f, 0.f, 0.f), Vector3f(0.f, 0.f, 1.f), Vector3f(0.f, 1.f, 0.f));
		cameraUBO.projection = VP.PerspectiveProjection(0.1f, 100.f, static_cast<float>(window.GetWidth()) / static_cast<float>(window.GetHeight()), 90.f * KM_DEG_2_RAD(float));
		cameraUBO.viewProjection = cameraUBO.view * cameraUBO.projection;

		constants.Model = M.TRS(M.Translation(0.f, 0.f, -2.f), M.YRotation(rotation * KM_DEG_2_RAD(float)), M.Scaling(1.f, 1.f, 1.f)).Transpose();

		rotation += 25.f * dt;

		uniformBuffer.UpdateBufferMemory(&device, &cameraUBO, sizeof(cameraUBO));

		ID3D12DescriptorHeap* heaps[] =
		{
			device.m_GPUResourcesHeap.Get(),
			device.m_GPUSamplersHeap.Get()
		};
			
		cCmdBuffer->CastToDX12()->GetRaw()->SetDescriptorHeaps(_countof(heaps), heaps);

		cCmdBuffer->BindConstants(&pipeline, 0, sizeof(constants), &constants);

		cCmdBuffer->BindBindingGroup(&pipeline, uniformDescriptor, 1);

		cCmdBuffer->BindBindingGroup(&pipeline, descriptor, 2);

		cCmdBuffer->DrawIndexed(static_cast<uint32_t>(indices.size()));

		cCmdBuffer->EndRendering();

		cCmdBuffer->EndLabel();

		const ICommandBuffer::MemoryBarrierInfo infoDepth2{
			.oldLayout = ICommandBuffer::Layout::DEPTH_STENCIL_OPTIMAL,
			.newLayout = ICommandBuffer::Layout::UNDEFINED,

			.syncSource{
				.stages = ICommandBuffer::PipelineStage::EARLY_FRAGMENT_TEST,
				.access = ICommandBuffer::Access::DEPTH_STENCIL_ATTACHMENT_WRITE
			},

			.syncDest{
				.stages = ICommandBuffer::PipelineStage::LATE_FRAGMENT_TEST,
				.access = ICommandBuffer::Access::DEPTH_STENCIL_ATTACHMENT_WRITE
			}
		};

		cCmdBuffer->AddMemoryBarrier(&depthBuffer, infoDepth2);

		const ICommandBuffer::MemoryBarrierInfo info2{
			.oldLayout = ICommandBuffer::Layout::COLOR_OPTIMAL,
			.newLayout = ICommandBuffer::Layout::PRESENT,

			.syncSource{
				.stages = ICommandBuffer::PipelineStage::COLOR_ATTACHMENT,
				.access = ICommandBuffer::Access::NONE
			},

			.syncDest{
				.stages = ICommandBuffer::PipelineStage::COLOR_ATTACHMENT,
				.access = ICommandBuffer::Access::COLOR_ATTACHMENT_WRITE
			}
		};

		cCmdBuffer->AddMemoryBarrier(swapChain.GetCurrentImage(), info2);

		cCmdBuffer->EndLabel();

		cCmdBuffer->Close();

		ICommandBuffer* submitCmdBuffers[] = { cCmdBuffer };
		graphicsQueue.SubmitCommandBuffer(submitCmdBuffers, swapChain.GetWaitPoints(frameIndex), swapChain.GetSignalPoints(frameIndex));

		swapChain.Present(&device, &graphicsQueue, frameIndex);

		frameIndex = (frameIndex + 1) % ISwapChain::MAX_FRAMES_IN_FLIGHT;

		window.UpdateWindow();

		if (windowResized)
		{
			windowResized = false;

			graphicsQueue.WaitIdle();

			scDesc = {
				.width = window.GetWidth(),
				.height = window.GetHeight()
			};

			swapChain.RecreateSwapChain(&device, scDesc);

			{
				D3D12_CPU_DESCRIPTOR_HANDLE rtvHandle = scRTVHeap->GetCPUDescriptorHandleForHeapStart();

				for (uint32_t i = 0; i < ISwapChain::MAX_FRAMES_IN_FLIGHT; ++i)
				{
					device.GetRaw()->CreateRenderTargetView(swapChain.GetImage(i)->CastToDX12()->GetRaw(), nullptr, rtvHandle);
					rtvHandle.ptr += rtvOffset;
				}
			}

			depthBuffer.DestroyImage(&device);

			depth.width = window.GetWidth();
			depth.height = window.GetHeight();

			depthBuffer.CreateImage(&device, depth);

			device.GetRaw()->CreateDepthStencilView(depthBuffer.GetRaw(), nullptr, sdepthRTVHeap->GetCPUDescriptorHandleForHeapStart());
		}
	}
}

//TEST(VKRHITest, ComputeRenderLoop)
//{
//	DX12Instance instance;
//	instance.CreateInstance();
//
//	bool windowResized = false;
//	Window window;
//	window.KooriCreateWindow(1920, 1080, "Vulkan Window");
//	window.SetResizeCallback(
//		[&](uint32_t _width, uint32_t _height)
//		{
//			static_cast<void>(_width);
//			static_cast<void>(_height);
//			windowResized = true;
//		}
//	);
//
//	DX12Device device;
//	device.CreateDevice(&instance);
//
//	DX12Queue graphicsQueue;
//	graphicsQueue.CreateQueue(&device, IQueue::Type::QUEUE_TYPE_GRAPHICS);
//
//	DX12CommandAllocator cmdAlloc;
//	cmdAlloc.CreateCommandAllocator(&device);
//
//	std::vector<ICommandBuffer*> cmdBuffers = cmdAlloc.AllocateCommandBuffers(&device, ISwapChain::MAX_FRAMES_IN_FLIGHT);
//
//	DX12SwapChain swapChain;
//	ISwapChain::Description scDesc{
//		.width = window.GetWidth(),
//		.height = window.GetHeight(),
//		.instance = GetModuleHandle(NULL),
//		.hwnd = window.GetHandle()
//	};
//	swapChain.CreateSwapChain(&instance, &device, scDesc);
//
//	DX12ShaderModule computeSM;
//	computeSM.CreateShaderModule(&device, IShaderModule::GetShaderData("Assets/Shaders/HelloTriangle/HelloTriangle.comp.spv"));
//
//	DX12Pipeline pipeline;
//	const IPipeline::ComputeDescription cPipeline{
//		.computeShader = {
//			.shader = &computeSM
//		}
//	};
//	pipeline.CreatePipeline(&device, cPipeline);
//
//	computeSM.DestroyShaderModule(&device);
//
//	IImage::Description computeImageDesc{
//		.width = window.GetWidth(),
//		.height = window.GetHeight(),
//		.channelCount = 4,
//		.format = IImage::Format::HONOU_FORMAT_R8G8B8A8_UNORM,
//		.usage = IImage::Usage((uint64_t)IImage::Usage::HOUNOU_USAGE_COLOR_ATTACHMENT |
//			(uint64_t)IImage::Usage::HOUNOU_USAGE_SAMPLED |
//			(uint64_t)IImage::Usage::HOUNOU_USAGE_TRANSFER_DST |
//			(uint64_t)IImage::Usage::HOUNOU_USAGE_TRANSFER_SRC |
//			(uint64_t)IImage::Usage::HOUNOU_USAGE_STORAGE)
//	};
//
//	DX12Image computeImage;
//	computeImage.CreateImage(&device, computeImageDesc);
//
//	DX12ImageView computeView;
//	computeView.CreateImageView(&device, &computeImage);
//
//	DX12DescriptorAllocator descriptorAllocator{};
//	descriptorAllocator.CreateDescriptorAllocator(&device);
//
//	IBindingGroup* descriptor = descriptorAllocator.AllocateDescriptor(&device, &pipeline, 0);
//	descriptor->Update(&device, &computeView, 0, true);
//
//	uint32_t frameIndex = 0;
//
//	while (!window.WindowShouldClose())
//	{
//		swapChain.Acquire(&device, frameIndex);
//
//		ICommandBuffer* cCmdBuffer = cmdBuffers[frameIndex];
//
//		cCmdBuffer->Reset();
//
//		cCmdBuffer->Open();
//
//		ICommandBuffer::MemoryBarrierInfo barrierInfo{
//			.oldLayout = ICommandBuffer::Layout::UNDEFINED,
//			.newLayout = ICommandBuffer::Layout::UNORDERED_ACCESS,
//
//			.syncSource{
//				.stages = ICommandBuffer::PipelineStage::TRANSFER,
//				.access = ICommandBuffer::Access::NONE
//			},
//
//			.syncDest{
//				.stages = ICommandBuffer::PipelineStage::COMPUTE_SHADER,
//				.access = ICommandBuffer::Access::SHADER_WRITE
//			}
//		};
//
//		cCmdBuffer->AddMemoryBarrier(&computeImage, barrierInfo);
//
//		cCmdBuffer->BindPipeline(&pipeline);
//
//		cCmdBuffer->BindBindingGroup(&pipeline, descriptor, 0);
//
//		cCmdBuffer->Dispatch((window.GetWidth() + 15) / 16, (window.GetHeight() + 15) / 16, 1);
//
//		barrierInfo = {
//			.oldLayout = ICommandBuffer::Layout::UNORDERED_ACCESS,
//			.newLayout = ICommandBuffer::Layout::TRANSFER_SRC,
//
//			.syncSource{
//				.stages = ICommandBuffer::PipelineStage::COMPUTE_SHADER,
//				.access = ICommandBuffer::Access::SHADER_WRITE
//			},
//
//			.syncDest{
//				.stages = ICommandBuffer::PipelineStage::TRANSFER,
//				.access = ICommandBuffer::Access::TRANSFER_READ
//			}
//		};
//
//		cCmdBuffer->AddMemoryBarrier(&computeImage, barrierInfo);
//
//		barrierInfo = {
//			.oldLayout = ICommandBuffer::Layout::UNDEFINED,
//			.newLayout = ICommandBuffer::Layout::TRANSFER_DST,
//
//			.syncSource{
//				.stages = ICommandBuffer::PipelineStage::TRANSFER,
//				.access = ICommandBuffer::Access::NONE
//			},
//
//			.syncDest{
//				.stages = ICommandBuffer::PipelineStage::TRANSFER,
//				.access = ICommandBuffer::Access::TRANSFER_WRITE
//			}
//		};
//
//		cCmdBuffer->AddMemoryBarrier(swapChain.GetCurrentImage(), barrierInfo);
//
//		cCmdBuffer->Copy(swapChain.GetCurrentImage(), &computeImage);
//
//		barrierInfo = {
//			.oldLayout = ICommandBuffer::Layout::TRANSFER_DST,
//			.newLayout = ICommandBuffer::Layout::PRESENT,
//
//			.syncSource{
//				.stages = ICommandBuffer::PipelineStage::TRANSFER,
//				.access = ICommandBuffer::Access::TRANSFER_WRITE
//			},
//
//			.syncDest{
//				.stages = ICommandBuffer::PipelineStage::NONE,
//				.access = ICommandBuffer::Access::NONE
//			}
//		};
//
//		cCmdBuffer->AddMemoryBarrier(swapChain.GetCurrentImage(), barrierInfo);
//
//		cCmdBuffer->Close();
//
//		ICommandBuffer* submitCmdBuffers[] = { cmdBuffers[frameIndex] };
//		graphicsQueue.SubmitCommandBuffer(submitCmdBuffers, swapChain.GetWaitPoints(frameIndex), swapChain.GetSignalPoints(frameIndex));
//
//		swapChain.Present(&device, &graphicsQueue, frameIndex);
//
//		frameIndex = (frameIndex + 1) % ISwapChain::MAX_FRAMES_IN_FLIGHT;
//
//		window.UpdateWindow();
//
//		if (windowResized)
//		{
//			windowResized = false;
//
//			device.WaitIdle();
//
//			for (int i = 0; i < ISwapChain::MAX_FRAMES_IN_FLIGHT; ++i)
//			{
//				computeImage.DestroyImage(&device);
//				computeImageDesc.width = window.GetWidth();
//				computeImageDesc.height = window.GetHeight();
//				computeImage.CreateImage(&device, computeImageDesc);
//
//				descriptor->Update(&device, &computeView, 0, true);
//			}
//
//			scDesc = {
//				.width = window.GetWidth(),
//				.height = window.GetHeight()
//			};
//			swapChain.RecreateSwapChain(&device, scDesc);
//		}
//	}
//
//	graphicsQueue.WaitIdle();
//	// or device.WaitIdle();
//
//	descriptorAllocator.FreeDescriptor(&device, descriptor);
//	descriptorAllocator.DestroyDescriptorAllocator(&device);
//
//	computeImage.DestroyImage(&device);
//
//	computeView.DestroyImageView(&device);
//
//	pipeline.DestroyPipeline(&device);
//
//	swapChain.DestroySwapChain(&instance, &device);
//
//	cmdAlloc.FreeCommandBuffers(&device, cmdBuffers);
//	cmdAlloc.DestroyCommandAllocator(&device);
//
//	device.DestroyDevice();
//	instance.DestroyInstance();
//
//	window.KooriDestroyWindow();
//}