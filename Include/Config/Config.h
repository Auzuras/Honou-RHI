#ifndef HONOU_CONFIG_H
#define HONOU_CONFIG_H

#include <Macros/LogMacro.h>
#include <Macros/Assert.h>

KOORI_DECLARE_LOG_CHANNEL(RHI);
KOORI_DECLARE_LOG_CHANNEL_CHILD(Vulkan, RHI);
KOORI_DECLARE_LOG_CHANNEL_CHILD(DX12, RHI);

#define HONOU_LOG(...)

#define HOUNOU_TRACE(_channel, _message, _details)	KOORI_TRACE(_channel, _message, _details)

#define HOUNOU_DEBUG(_channel, _message, _details)	KOORI_DEBUG(_channel, _message, _details)

#define HOUNOU_INFO(_channel, _message, _details)	KOORI_INFO(_channel, _message, _details)

#define HOUNOU_WARN(_channel, _message, _details)	KOORI_WARN(_channel, _message, _details)

#define HOUNOU_ERROR(_channel, _message, _details)	KOORI_ERROR(_channel, _message, _details)

#define HOUNOU_FATAL(_channel, _message, _details)	KOORI_FATAL(_channel, _message, _details)

#define HOUNOU_ASSERT(_expr, _details)				KOORI_CHECK(_expr, _details)

#endif //HONOU_CONFIG_H