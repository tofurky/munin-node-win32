# Simple Makefile to cross-compile munin-node-win32 using MinGW on Linux
CXX = x86_64-w64-mingw32-g++
CXXFLAGS = -O2 -Wall -I. -Isrc -D_WIN32_WINNT=0x0600 -DUNICODE -D_UNICODE -D_CONSOLE
LDFLAGS = -lws2_32 -liphlpapi -lpdh -lmsi -lshlwapi -lversion -lole32 -static

SRCS = \
	src/StdAfx.cpp \
	src/core/JCSocket.cpp \
	src/core/munin-node.cpp \
	src/core/MuninNodeClient.cpp \
	src/core/MuninNodePlugin.cpp \
	src/core/MuninNodeServer.cpp \
	src/core/MuninNodeSettings.cpp \
	src/core/MuninPluginManager.cpp \
	src/core/Service.cpp \
	src/core/TString.cpp \
	src/extra/iniFile.cpp \
	src/extra/registry.cpp \
	src/extra/verinfo.cpp \
	src/extra/XEventLog.cpp \
	src/plugins/PerfCounterMuninNodePlugin.cpp \
	src/plugins/RegistryMuninNodePlugin.cpp \
	src/plugins/cpu/CpuMuninNodePlugin.cpp \
	src/plugins/disk/DiskMuninNodePlugin.cpp \
	src/plugins/disk/DiskTimeMuninNodePlugin.cpp \
	src/plugins/disk/HDMuninNodePlugin.cpp \
	src/plugins/disk/SMARTMuninNodePlugin.cpp \
	src/plugins/disk/SmartReader.cpp \
	src/plugins/memory/MemoryMuninNodePlugin.cpp \
	src/plugins/process/ProcessesMuninNodePlugin.cpp \
	src/plugins/mbm/MBMMuninNodePlugin.cpp \
	src/plugins/speedfan/SpeedFanNodePlugin.cpp \
	src/plugins/network/NetworkMuninNodePlugin.cpp \
	src/plugins/external/ConsolePipe.cpp \
	src/plugins/external/ExternalMuninNodePlugin.cpp \
	src/plugins/uptime/UptimeMuninNodePlugin.cpp \
	src/plugins/disk/SMART/PowerOffRetractMuninNodePlugin.cpp \
	src/plugins/disk/SMART/ReportedUncorrMuninNodePlugin.cpp \
	src/plugins/disk/SMART/SpinRetryMuninNodePlugin.cpp \
	src/plugins/disk/SMART/SeekErrorMuninNodePlugin.cpp \
	src/plugins/disk/SMART/ReallocSectorMuninNodePlugin.cpp \
	src/plugins/disk/SMART/StartStopMuninNodePlugin.cpp \
	src/plugins/disk/SMART/ReadErrorMuninNodePlugin.cpp \
	src/plugins/disk/SMART/OnlineMuninNodePlugin.cpp \
	src/plugins/disk/SMART/SpinUpMuninNodePlugin.cpp

OBJS = $(SRCS:.cpp=.o)
TARGET = munin-node.exe

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) -o $@ $^ $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJS) $(TARGET)
