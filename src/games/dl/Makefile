.PHONY: dump config split iso FORCE elf ps2dev ee-gcc296 ee-gcc29 ee-gcc-sn136 ee-gcc32 level-config level-names level-split level-sources level level-check
.DEFAULT_GOAL := elf

SHELL := /bin/bash
export PATH := /usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin:$(PATH)

# Setup needed paths
PYTHON := /usr/bin/python3
MKDIR := /usr/bin/mkdir
FIND := /usr/bin/find

# Set game folder names
FOLDER_RAC = rac
FOLDER_GC = gc
FOLDER_UYA = uya
FOLDER_DL = dl

# Get game path and setup relative paths
CONTAINER_ROOT = /ProjectRYNO
GAME := $(notdir $(CURDIR))
ASSETS = $(CONTAINER_ROOT)/assets/$(GAME)
CONFIG = $(CONTAINER_ROOT)/$(GAME)/config
TOOLS = $(CONTAINER_ROOT)/tools


ifeq ($(GAME),$(FOLDER_RAC))
	BASENAME = SCUS_971.99
else ifeq ($(GAME),$(FOLDER_GC))
	BASENAME = SCUS_972.68
else ifeq ($(GAME),$(FOLDER_UYA))
	BASENAME = SCUS_973.53
else ifeq ($(GAME),$(FOLDER_DL))
    BASENAME = SCUS_974.65
else
    $(error Unknown game directory: $(GAME). Expected d$(FOLDER_RAC), $(FOLDER_GC), $(FOLDER_UYA), or $(FOLDER_DL))
endif

CROSS = /usr/bin/mips-linux-gnu
RATCHET_CLI ?= /opt/ratchet-ps2/ratchet-ps2
CLI_CONFIG ?= $(ASSETS)/config.ini
PS2DEV_DIR ?= /opt/ps2dev
EEGCC = $(PS2DEV_DIR)/ee/bin/ee-gcc
EEGXX = $(PS2DEV_DIR)/ee/bin/ee-g++
# SVO3 and iksemel are Sony middleware built with SCE ee-gcc 2.96 (see DOCS/libraries/SVO3_TAIL_CALL_BLOCKERS.md).
# Its 32-bit binaries need the stat shim on Docker Desktop bind mounts.
EEGCC296_DIR ?= /opt/ee-gcc2.96
EEGCC296_URL = https://github.com/decompme/compilers/releases/download/compilers/ee-gcc2.96.tar.xz
EEGCC296 = LD_PRELOAD=$(EEGCC296_DIR)/ee296_statshim.so $(EEGCC296_DIR)/bin/ee-gcc
EEGXX296 = LD_PRELOAD=$(EEGCC296_DIR)/ee296_statshim.so $(EEGCC296_DIR)/bin/ee-g++
EEAS296 = LD_PRELOAD=$(EEGCC296_DIR)/ee296_statshim.so $(EEGCC296_DIR)/ee/bin/as
EEGCC29_DIR ?= /opt/ee-gcc2.9-990721
EEGCC29_URL = https://github.com/decompme/compilers/releases/download/compilers/ee-gcc2.9-990721.tar.xz
EEGCC29_SHA256 = ad2ea68afff2be25d21a1d51a75e8a0eea8f259018e6580622355cd01b95676b
EEGCC29 = LD_PRELOAD=$(EEGCC296_DIR)/ee296_statshim.so $(EEGCC29_DIR)/bin/ee-gcc
EEAS29 = LD_PRELOAD=$(EEGCC296_DIR)/ee296_statshim.so $(EEGCC29_DIR)/ee/bin/as
EEGCC29_01_DIR ?= /opt/ee-gcc2.9-991111-01
EEGCC29_01_URL = https://github.com/decompme/compilers/releases/download/compilers/ee-gcc2.9-991111-01.tar.xz
EEGCC29_01_SHA256 = ed684fd98f89d36b0121caab311052089103e3b36241fcef4338cc9ea41c75b8
EEGCC29_01 = LD_PRELOAD=$(EEGCC296_DIR)/ee296_statshim.so $(EEGCC29_01_DIR)/bin/ee-gcc
EEAS29_01 = LD_PRELOAD=$(EEGCC296_DIR)/ee296_statshim.so $(EEGCC29_01_DIR)/ee/bin/as
# Medius rt_msg_client was compiled with SCE ee-gcc 3.2 (temporaries from t7 down); see
# DOCS/libraries/MEDIUS.md, batch 44. Its output is assembled with the 2.96 assembler.
EEGCC32_DIR ?= /opt/ee-gcc3.2-040921
EEGCC32_URL = https://github.com/decompme/compilers/releases/download/compilers/ee-gcc3.2-040921.tar.xz
EEGCC32_SHA256 = 8c60ca7482523190e999524a7e4de2379dcf7ffee543c1b5663bfdf6a80ebf0f
EEGCC32 = LD_PRELOAD=$(EEGCC296_DIR)/ee296_statshim.so $(EEGCC32_DIR)/bin/ee-gcc
EESN136_DIR ?= /opt/ee-gcc2.95.3-136
EESN136_URL = https://github.com/decompme/compilers/releases/download/compilers/ee-gcc2.95.3-136.tar.gz
EESN136_SHA256 = 3b6ae6897229ad005aaf1b0afaa1f3cb46e74b4c21a42e01130c07c0c598067f
WIBO ?= /opt/wibo-1.2.0
WIBO_URL = https://github.com/decompals/wibo/releases/download/1.2.0/wibo-i686
WIBO_SHA256 = 2575d3b0a2f408b2c2b0850db56f1af5d005a138394a6774eba77b6708ecc304
EESN136 = $(WIBO) $(EESN136_DIR)/bin/ee-gcc.exe
EEAS_SN136 = $(WIBO) $(EESN136_DIR)/lib/gcc-lib/ee/2.95.3/as.exe

# GUI companion files are linked into their original game objects by GAME_SN_RECIPE.
GUI_PART_C = code/game/projectgui/menu/menucheatsInput.c code/game/projectgui/menu/menucontrolsWidgets.c
GUI_PART_CPP = code/game/projectgui/menu/menuplanetSearch.cpp code/game/projectgui/menu/menumissionList.cpp \
	code/game/projectgui/hud/hudmpnodeSplit.cpp code/game/projectgui/hud/hudmpnodePulse.cpp

# Per-function compiler profiles for particle effects in partupd.o.
PARTUPD_PROFILES = 002 011 015 023 028 029 053 074 085 089 092 097 111 127
PARTUPD_C = $(PARTUPD_PROFILES:%=code/game/partupd%.c)
PARTUPD_OBJS = $(PARTUPD_PROFILES:%=$(OBJ_DIR)/game/partupd%.part.o)

# Per-function compiler profiles for weapon and showcase functions in weapons.o.
WEAPONS_PROFILES = DrawReticule MPCalcProjectileVelocity CalculateTrajectory VelOrientExternal CreateMoby UpgradeModeUpdate PostFXShowcase PostFXScreen ShowcaseGadget ShowcaseSide
WEAPONS_C = $(WEAPONS_PROFILES:%=code/game/weapons%.c)
WEAPONS_OBJS = $(WEAPONS_PROFILES:%=$(OBJ_DIR)/game/weapons%.part.o)

# Per-function compiler profiles for functions in mobyutil.o.
MOBYUTIL_PROFILES = SpawnBolts CubicInterpVec GetGroundZ SegmentIntersect2D DamageSphereAtPos CollDamageMobyDirectdupe2 CollWaterHeight CollMovingSphere RegisterLameShadow randPrimPoints AccelDeltdupe2 MistDeathEffect DecomposeMtx4ToAng UpdateColorFlash RandomizeVector RandomizeVectordupe2 RandomizeVectorRange IsPntInCylinder IsPntInSphere decompressVector MayaFrameTrigger UpdateMotionBlur AttachMobyToJoint ComputeTargetScore autoTarget3D GetLocalSpaceVector FindGravityCageMatch AlignWithNormal DrawGlowFX BlowCorn DrawDestroyIcon FindVisibleContextCommand BotResetGlobalComm GetShadowSurface GetRandomShadowPoints GetRandomShadowSurfacePoint GetRandomShadowSurfacePoints
MOBYUTIL_C = $(MOBYUTIL_PROFILES:%=code/game/mobyutil%.c)
MOBYUTIL_OBJS = $(MOBYUTIL_PROFILES:%=$(OBJ_DIR)/game/mobyutil%.part.o)

# Per-function compiler profiles for functions in move.o.
MOVE_PROFILES = MoveSystemInit MoveSystemUpdate MVECollision2 MVEGetGroundInfo2 MVESpawnHitGroundDust MVESpawnWaterSplash
MOVE_C = $(MOVE_PROFILES:%=code/game/move%.c)
MOVE_OBJS = $(MOVE_PROFILES:%=$(OBJ_DIR)/game/move%.part.o)

# Per-function compiler profiles for functions in move.o.
MOTION_PROFILES = MVEDrawImpactEffect Move2 MoveSystemUpdateAttach ProcessDamage2dupe2 UpdateReaction2 UpdateReactionEffects
MOTION_C = $(MOTION_PROFILES:%=code/game/motion%.c)
MOTION_OBJS = $(MOTION_PROFILES:%=$(OBJ_DIR)/game/motion%.part.o)

# Separate SN compiler profiles for effects and transitions.
EFFECTS_PART_NAMES = quadDrawBillboard transitionUpdateMovieMobys transitionMovieRobotEyeGlow FXUtilCubicLineSetUpdate FXUtilCubicLineDraw FXUtilDrawShellEdgeFaded FXUtilBuildCubicLineGeometry FXUtilDrawLayeredRing FXUtilSetupRingStripVerts transitionPre
EFFECTS_PART_C = $(EFFECTS_PART_NAMES:%=code/game/%.c)
EFFECTS_PART_OBJS = $(EFFECTS_PART_NAMES:%=$(OBJ_DIR)/game/%.part.o)

BOOT_PART_C = code/game/bootPartSetMovieDrawSmallVIFChain.c code/game/bootPartProcessManipulators.c code/game/bootPartLoadIOPModuleQueue.c code/game/bootPartClearDrawBufferLarge.c code/game/bootPartSTCalculateExterminatorCardVisibility.c code/game/bootPartSkyInitNightSprites.c code/game/bootPartPostEffectsCreateFrameBufferAlphaFromDepthimm.c code/game/bootPartTransitionPreSpace.c code/game/bootPartNewPostUpdateMobyBsphere.c code/game/bootPartVU1setScissor.c code/game/bootPartSTScale.c code/game/bootPartCreatePointLight.c code/game/bootPartStashSendData.c code/game/bootPartPostEffectsAddStrips.c code/game/bootPartmodepop.c code/game/bootPartTransitionDrawSpace.c code/game/bootPartmodemovieInit.c code/game/bootPartFontSet.c code/game/bootPartFontPrintdupe2.c code/game/bootPartmusicTransition.c code/game/bootPartGuiDrawDecoratedWindow.c code/game/bootPartFXDrawCamFacingPoly.c code/game/bootPartDrawTfrag.c

# Per-function SN flags for boot update functions.
UPDATE_PART_NAMES = camera0HandleSpecialTargetUpVec moby4249Update moby4249Detonate moby4265DrawParticleTrail moby4265PostFXHitLayer01 moby6295Update3709 moby7326ConcreteEffectByPos moby7326SpawnSmoke moby7326Init moby8374Spawn moby9747UpdatePointLights moby4265Update
UPDATE_PART_C = $(UPDATE_PART_NAMES:%=code/game/update/%.c)
UPDATE_PART_OBJS = $(UPDATE_PART_NAMES:%=$(OBJ_DIR)/game/update/%.part.o)

# Collect sources
SRC_C   = $(filter-out code/game/guber/heroStateTransitions.c $(UPDATE_PART_C) code/game/guber/resetHero.c code/game/guber/handleGadgetSwitching.c code/game/guber/handleDamage.c code/game/guber/relativeZAngle.c code/game/guber/mpFPSCam_NetTargeting.c code/game/guber/doBehavior.c code/game/guber/doBehavior_Swing.c code/game/guber/updateGameController.c code/game/guber/gameControllerEndGame.c code/game/guber/getResurrectionSpot.c code/game/projectgui/menu/menuSkinModel.c code/game/projectgui/pausemode/memcardButtons.c code/game/projectgui/menu/menuMods.c code/game/projectgui/menu/menuPlanets.c code/game/projectgui/hud/hudBonus.c code/game/projectgui/hud/hudRewards.c code/game/projectgui/hud/hudView.c code/game/projectgui/hud/hudCursor.c code/game/projectgui/hud/hudMap.c code/game/projectgui/guiDialog.c code/game/projectgui/guiFrames.c code/game/projectgui/guiCursor.c $(BOOT_PART_C) code/game/mathSphere.c code/game/mathSlerp.c code/game/waterHeight.c code/game/soundClass.c code/game/soundPlay.c code/game/soundUpdate.c code/game/soundPan.c code/game/shadowDraw.c code/game/padUpdate.c code/game/hudRotated.c code/game/hudBank.c $(EFFECTS_PART_C) code/game/fpsCamInit.c code/game/fpsCamReset.c code/game/fpsCamHandleExtension.c code/game/setMobyCollPill.c code/game/getMobyBangleVolume.c code/game/getMobyCornVerts.c code/game/getMobyJointMatrix.c code/game/processMobyTeamTexs.c code/game/drawMobysSetup.c code/game/moby2dDraw.c code/game/buildOcclVisibility.c code/game/initViewContext.c code/game/calcWorldSpaceUV.c code/game/drawSprite.c code/game/fastDrawStripInit.c code/game/freezeUpdate.c code/game/freezeOrient.c code/game/path3D.c code/game/path2D.c code/game/navSteer.c code/game/navCollect.c $(MOVE_C) $(MOTION_C) $(MOBYUTIL_C) code/game/camera_BlendCamsPosQuat.c code/game/handleCameraShake.c code/game/camera_UpdateHeroInfo.c code/game/cam_HandleHotspots.c code/game/camera_StartShake.c code/game/navClosest.c code/game/navUpdate.c code/game/navRoute.c code/game/navInside.c code/game/navSphere.c code/game/initSystem.c code/game/attachPaintJobTextures.c code/game/setUpVisGif.c code/game/parsePermGsRam.c code/game/parseTfrag.c code/game/loadLevelData.c code/game/parseNpcChunk.c code/game/pushMobyStack.c $(WEAPONS_C) code/game/chunkSpawn.c code/game/chunkInit.c code/game/chunkBlock.c code/game/chunkSphere.c code/game/chunkCollision.c code/game/chunkPrune.c code/game/chunkRot.c code/game/helpUpdate.c code/game/bmainUpdate.c $(PARTUPD_C) code/game/draw2dMap.c code/game/draw2dUvs.c code/game/cameraOrbit.c $(GUI_PART_C) code/game/transitionDraw.c code/game/transitionRules.c code/game/transitionIcons.c code/game/moveAnim.c code/game/FXSpawnElectric.c code/game/FXSpawnFrozen.c code/game/cameraSpring.c code/game/drawCamera.c code/newlib/libm/upstream/% code/game/levels/%,$(shell $(FIND) code -type f -name '*.c'))
SRC_S = $(shell $(FIND) code -type f -name '*.s' | grep -v "asm/matchings\|asm/nonmatchings\|asm/build/core.bss.data.s\|asm/build/bss.data.s\|asm/build/cod/001A5180.bss.s\|asm/build/bss/00221080.bss.s")
# code/game/levels/ holds level-image-only sources; boot never links them.
SRC_CPP = $(filter-out code/game/bootEntry.cpp $(GUI_PART_CPP) code/game/levels/% code/game/update/moby8076Damage.cpp code/game/update/moby4265Elec.cpp code/game/update/moby8244Closest.cpp code/game/update/moby5025Explode.cpp,$(shell $(FIND) code -type f -name '*.cpp'))
SRC_BIN = $(shell [ -d assets ] && $(FIND) assets -type f -name '*.bin' || true)
INCLUDE = -Icode/include

BUILD_DIR = build
OBJ_DIR = $(BUILD_DIR)/code
TARGET = $(BUILD_DIR)/boot_elf.elf
ELF_ENTRYPOINT = ENTRYPOINT

OBJS = $(SRC_S:code/%.s=$(OBJ_DIR)/%.o) \
    	$(SRC_CPP:code/%.cpp=$(OBJ_DIR)/%.o) \
    	$(SRC_C:code/%.c=$(OBJ_DIR)/%.o) \
		$(SRC_BIN:assets/%.bin=$(BUILD_DIR)/assets/%.o)

ALLOW_NONMATCHING ?= 0
COMMON_COMPILE_FLAGS = -G8 -O2 -ffast-math -fno-exceptions -Wa,-EL -Wa,-Icode/include -Wa,-no-pad-sections
# Measured sound profile; see DOCS/sound/989SND_MATCHING.md.
# SN v1.36 packs scalar register saves with -fopt-stack. The assembler's -g
# preserves compiler NOPs and delay slots; this is required for exact matching.
# The assembly adapter reproduces legacy six-word loops from compiler output.
# The only division has a constant, nonzero divisor (741).
SOUND_COMPILE_FLAGS = -G16 -O2 -fopt-stack -mno-check-zero-division
SOUND_AS_FLAGS = -EL -G8 -g
ifeq ($(ALLOW_NONMATCHING),1)
	COMMON_COMPILE_FLAGS += -DALLOW_NONMATCHING
endif

# Flags chosen by measured byte matches across SVO3 (see SVO3_TAIL_CALL_BLOCKERS.md).
# 2.96 has no compiler headers of its own; newlib and the generic builtin headers are shared.
SVO3_COMPILE_FLAGS = -G0 -Os -fno-exceptions -mno-split-addresses -falign-functions=4 -falign-loops=1 -falign-jumps=1 -falign-labels=1 \
	-isystem $(PS2DEV_DIR)/ee/ee/include -isystem $(PS2DEV_DIR)/ee/lib/gcc-lib/ee/3.2.3/include
ifeq ($(ALLOW_NONMATCHING),1)
	SVO3_COMPILE_FLAGS += -DALLOW_NONMATCHING
endif
# CHttp downloadBody: retail shows none of the -Os GCSE code hoisting of its identical Recv arms,
# while the rest of CHttp needs GCSE, so it is built alone without it (DECISIONS D14).
$(OBJ_DIR)/svo3/CHttp_downloadBody.o: SVO3_COMPILE_FLAGS += -fno-gcse
# Sony's bundled assembler (2.10-ee) omits the MIPS III hazard nops that ps2dev ee-as inserts.
# -g stops Sony as from filling delay slots itself; retail SVO3 was assembled that way (DECISIONS K07).
SVO3_AS_FLAGS = -EL -G0 -g -Icode/include
# iksemel matches without -g; keep its flags separate.
IKSEMEL_AS_FLAGS = -EL -G0 -Icode/include
# iksemel ships with SVO3 and uses the same compiler. Retail schedules lui/lw pairs apart
# (iks_stack_new), which -mno-split-addresses prevents (see DOCS/libraries/IKSEMEL.md).
IKSEMEL_COMPILE_FLAGS = $(filter-out -mno-split-addresses,$(SVO3_COMPILE_FLAGS))

# Medius rt_memory: measured retail matches with default split-address and alignment passes;
# retail pads labels after unconditional branches to 8 bytes (rt_memory_allocate).
# Enable additional objects here as their C replacements are verified.
MEDIUS_OBJECTS = $(OBJ_DIR)/medius/rt_util/rt_memory.o $(OBJ_DIR)/medius/rt_util/rt_constraint.o \
	$(OBJ_DIR)/medius/rt_util/rt_string.o $(OBJ_DIR)/medius/rt_util/rt_mutex.o \
	$(OBJ_DIR)/medius/rt_util/rt_pack.o $(OBJ_DIR)/medius/rt_util/rt_msg_util.o $(OBJ_DIR)/medius/rt_util/rt_timebase.o \
	$(OBJ_DIR)/medius/rt_util/rt_circ_buf.o $(OBJ_DIR)/medius/rt_util/rt_ip.o \
	$(OBJ_DIR)/medius/rt_util/rt_list_buf.o $(OBJ_DIR)/medius/rt_util/rt_time.o \
	$(OBJ_DIR)/medius/rt_util/rt_mtrandgen.o $(OBJ_DIR)/medius/rt_util/ps2/rt_mutex_platform.o \
	$(OBJ_DIR)/medius/rt_util/ps2/rt_time_platform.o $(OBJ_DIR)/medius/rt_util/rt_token.o \
	$(OBJ_DIR)/medius/rt_crypt/src/md5.o $(OBJ_DIR)/medius/rt_crypt/src/RC4.o \
	$(OBJ_DIR)/medius/rt_crypt/src/md2.o $(OBJ_DIR)/medius/rt_crypt/src/SHA1.o \
	$(OBJ_DIR)/medius/rt_crypt/src/md4.o $(OBJ_DIR)/medius/rt_crypt/src/rt_crypt_public.o \
	$(OBJ_DIR)/medius/rt_crypt/src/rt_crypt.o $(OBJ_DIR)/medius/rt_crypt/src/LargeInt.o \
	$(OBJ_DIR)/medius/rt_crypt/src/RSA.o $(OBJ_DIR)/medius/rt_cert/src/OID.o \
	$(OBJ_DIR)/medius/dme_client/src/DmeInterfaceManager.o $(OBJ_DIR)/medius/MediusClientLibrary/src/stringmanager.o \
	$(OBJ_DIR)/medius/dme_client/src/DmeRegister.o $(OBJ_DIR)/medius/MediusDList/src/MediusDMetaType.o \
	$(OBJ_DIR)/medius/rt_util/rt_parse.o $(OBJ_DIR)/medius/dme_client/src/DmeList.o \
	$(OBJ_DIR)/medius/MediusDList/src/MediusDList_shared.o \
	$(OBJ_DIR)/medius/StreamMedia/src/sequence.o $(OBJ_DIR)/medius/StreamMedia/src/vsequence.o \
	$(OBJ_DIR)/medius/MediusClientLibrary/src/MediusClans.o $(OBJ_DIR)/medius/MediusClientLibrary/src/MediusClient.o \
	$(OBJ_DIR)/medius/MediusClientLibrary/src/register.o \
	$(OBJ_DIR)/medius/rt_crypt/src/ps2/LargeInt_platform.o \
	$(OBJ_DIR)/medius/rt_crypt/src/ps2/RC_platform.o \
	$(OBJ_DIR)/medius/rt_crypt/src/ps2/SHA1_platform.o \
	$(OBJ_DIR)/medius/rt_crypt/src/ps2/md5_platform.o \
	$(OBJ_DIR)/medius/rt_util/ps2/rt_mtrandgen_platform.o \
	$(OBJ_DIR)/medius/rt_crypt/src/rt_crypt_client.o \
	$(OBJ_DIR)/medius/dme_client/src/DmeMetrics.o \
	$(OBJ_DIR)/medius/rt_crypt/src/RSA2048.o \
	$(OBJ_DIR)/medius/dme_client/src/DmeAddress.o \
	$(OBJ_DIR)/medius/MediusClientLibrary/src/MediusBilling.o $(OBJ_DIR)/medius/MediusClientLibrary/src/MediusFileServices.o \
	$(OBJ_DIR)/medius/MediusDList/src/MediusDType.o $(OBJ_DIR)/medius/MediusDList/src/MediusDArgList.o \
	$(OBJ_DIR)/medius/dme_object/src/DmeObject.o $(OBJ_DIR)/medius/MediusMessage/src/MediusMessage.o \
	$(OBJ_DIR)/medius/MediusClientLibrary/src/callback.o \
	$(OBJ_DIR)/medius/dme_client/src/DmeLocal.o $(OBJ_DIR)/medius/MediusDList/src/MediusDList.o \
	$(OBJ_DIR)/medius/rt_comm/src/rt_comm.o $(OBJ_DIR)/medius/rt_comm/src/ps2/scei/rt_comm_platform.o \
	$(OBJ_DIR)/medius/rt_udp/src/rt_p2p.o $(OBJ_DIR)/medius/rt_udp/src/rt_udp.o \
	$(OBJ_DIR)/medius/rt_msg/src/rt_msg_client/rt_msg_client.o $(OBJ_DIR)/medius/dme_object/src/DmeObjectLocal.o \
	$(OBJ_DIR)/medius/StreamMedia/src/StreamMedia.o $(OBJ_DIR)/medius/dme_client/src/Dme.o \
	$(OBJ_DIR)/medius/rt_libnet/ee/src/libnet.o $(OBJ_DIR)/medius/rt_libnet/ee/src/libnetb.o \
	$(OBJ_DIR)/medius/dme_object/src/DmeObjectMessage.o $(OBJ_DIR)/medius/rt_ssl/src/SSLLib.o $(OBJ_DIR)/medius/rt_cert/src/x509.o \
	$(OBJ_DIR)/medius/StreamMedia/src/codec.o $(OBJ_DIR)/medius/MediusDList/src/MediusDPlayerList.o \
	$(OBJ_DIR)/medius/rt_libnet/ee/src/platform.o $(OBJ_DIR)/medius/rt_udp/src/rt_udp_mgr.o \
	$(OBJ_DIR)/medius/dme_client/src/DmeMessage.o $(OBJ_DIR)/medius/dme_object/src/ClientMgr.o $(OBJ_DIR)/medius/dme_object/src/DmeObjectRegister.o $(OBJ_DIR)/medius/rt_upnp/src/rt_upnp.o $(OBJ_DIR)/medius/dme_client/src/DmeGameFind.o $(OBJ_DIR)/medius/dme_client/src/DmeToken.o $(OBJ_DIR)/medius/MediusDList/src/MediusDField.o $(OBJ_DIR)/medius/rt_util/ps2/rt_ac_util.o $(OBJ_DIR)/medius/rt_libnet/common/src/dma_pump.o $(OBJ_DIR)/medius/rt_ssl/src/ClientMsg.o $(OBJ_DIR)/medius/rt_ssl/src/master_secret.o $(OBJ_DIR)/medius/dme_client/src/rt_lanmessage.o
# Retail rt_parse and DmeRegister never tail-call: a wrapper returning another call's
# result keeps jal + jr. Every function in both matches with sibling calls disabled.
MEDIUS_NO_SIBCALL_OBJECTS = $(OBJ_DIR)/medius/rt_util/rt_parse.o $(OBJ_DIR)/medius/dme_client/src/DmeRegister.o
$(MEDIUS_NO_SIBCALL_OBJECTS): MEDIUS_COMPILE_FLAGS += -fno-optimize-sibling-calls
# Open-source PS2SDK headers (from the ps2dev toolchain) supply EE kernel and libcdvd
# declarations; Sony-only calls PS2SDK lacks are declared in code/sdk/sce_missing.h.
# The ee-gcc 2.96 package ships no compiler headers, so stddef.h/stdarg.h (pulled in by
# kernel.h) come from the ps2dev gcc's own include directory.
PS2SDK_FLAGS = -D_EE -isystem $(PS2DEV_DIR)/ps2sdk/ee/include -isystem $(PS2DEV_DIR)/ps2sdk/common/include \
	$(addprefix -isystem ,$(wildcard $(PS2DEV_DIR)/ee/lib/gcc-lib/ee/*/include))
MEDIUS_COMPILE_FLAGS = -G0 -O2 -fno-builtin -fno-common -ffunction-sections $(PS2SDK_FLAGS)
MEDIUS_AS_FLAGS = -EL -G0 -g -Icode/include
ifeq ($(ALLOW_NONMATCHING),1)
    MEDIUS_COMPILE_FLAGS += -DALLOW_NONMATCHING
endif

MEDIUS_CC = $(EEGCC296)
$(OBJ_DIR)/medius/rt_msg/src/rt_msg_client/rt_msg_client.o: MEDIUS_CC = $(EEGCC32)
$(OBJ_DIR)/medius/rt_msg/src/rt_msg_client/rt_msg_client.o: MEDIUS_ULD = 1
$(OBJ_DIR)/medius/rt_msg/src/rt_msg_client/rt_msg_client.o: | ee-gcc32

$(MEDIUS_OBJECTS): $(OBJ_DIR)/%.o: code/%.c
	@$(MKDIR) -p $(dir $@)
	$(MEDIUS_CC) -S $(MEDIUS_COMPILE_FLAGS) $(INCLUDE) $< -o $(@:.o=.s)
	$(PYTHON) $(TOOLS)/svo3_rodata_sections.py $(@:.o=.s)
	$(if $(MEDIUS_ULD),$(PYTHON) $(TOOLS)/uld_order.py $(@:.o=.s))
	$(EEAS296) $(MEDIUS_AS_FLAGS) $(@:.o=.s) -o $@

# Boot libdma matches the same historical 991111-01 toolchain used by libm.
# All boot SDK objects are assembled with the 2.96 assembler: like retail it fills jal/jr delay
# slots with stores and keeps 3-operand mult unexpanded; output is otherwise identical to 991111.
SDK_DMA_COMPILE_FLAGS = -G0 -O2 -fno-builtin
$(OBJ_DIR)/sdk/dma/libdma.o: code/sdk/dma/libdma.c code/sdk/dma/libdma.h Makefile | ee-gcc29-01
	@$(MKDIR) -p $(dir $@)
	$(EEGCC29_01) -S $(SDK_DMA_COMPILE_FLAGS) $(INCLUDE) $< -o $(@:.o=.s)
	$(EEAS296) -EL -G0 -Icode/include $(@:.o=.s) -o $@

# Retail boot multitap uses the same 991111-01 profile as DMA.
$(OBJ_DIR)/sdk/mtap/libmtap.o: code/sdk/mtap/libmtap.c code/sdk/mtap/libmtap.h Makefile | ee-gcc29-01
	@$(MKDIR) -p $(dir $@)
	$(EEGCC29_01) -S $(SDK_DMA_COMPILE_FLAGS) $(INCLUDE) $< -o $(@:.o=.s)
	$(EEAS296) -EL -G0 -Icode/include $(@:.o=.s) -o $@

$(OBJ_DIR)/sdk/mrpc/libmrpc.o: code/sdk/mrpc/libmrpc.c code/sdk/mrpc/libmrpc.h Makefile | ee-gcc29-01
	@$(MKDIR) -p $(dir $@)
	$(EEGCC29_01) -S $(SDK_DMA_COMPILE_FLAGS) $(INCLUDE) $< -o $(@:.o=.s)
	$(EEAS296) -EL -G0 -Icode/include $(@:.o=.s) -o $@

$(OBJ_DIR)/sdk/mpeg/libmpeg.o: code/sdk/mpeg/libmpeg.c code/sdk/mpeg/libmpeg.h $(TOOLS)/sdk_rodata_sections.py Makefile | ee-gcc29-01
	@$(MKDIR) -p $(dir $@)
	$(EEGCC29_01) -S $(SDK_DMA_COMPILE_FLAGS) $(INCLUDE) $< -o $(@:.o=.s)
	$(PYTHON) $(TOOLS)/sdk_rodata_sections.py $(@:.o=.s)
	$(EEAS296) -EL -G0 -Icode/include $(@:.o=.s) -o $@

# Each libgraph function's jump table fills its own registered rodata slot.
$(OBJ_DIR)/sdk/graph/libgraph.o: code/sdk/graph/libgraph.c code/sdk/graph/libgraph.h Makefile | ee-gcc29-01
	@$(MKDIR) -p $(dir $@)
	$(EEGCC29_01) -S $(SDK_DMA_COMPILE_FLAGS) $(INCLUDE) $< -o $(@:.o=.s)
	$(PYTHON) $(TOOLS)/svo3_rodata_sections.py $(@:.o=.s)
	$(EEAS296) -EL -G0 -Icode/include $(@:.o=.s) -o $@

$(OBJ_DIR)/sdk/graph/libgspath.o: code/sdk/graph/libgspath.c Makefile | ee-gcc29-01
	@$(MKDIR) -p $(dir $@)
	$(EEGCC29_01) -S $(SDK_DMA_COMPILE_FLAGS) $(INCLUDE) $< -o $(@:.o=.s)
	$(EEAS296) -EL -G0 -Icode/include $(@:.o=.s) -o $@

$(OBJ_DIR)/sdk/vu0/libvu0.o: code/sdk/vu0/libvu0.c Makefile | ee-gcc29-01
	@$(MKDIR) -p $(dir $@)
	$(EEGCC29_01) -S $(SDK_DMA_COMPILE_FLAGS) $(INCLUDE) $< -o $(@:.o=.s)
	$(EEAS296) -EL -G0 -Icode/include $(@:.o=.s) -o $@

$(OBJ_DIR)/sdk/cdvd/libcdvd.o: code/sdk/cdvd/libcdvd.c code/sdk/cdvd/libcdvd.h Makefile | ee-gcc29-01
	@$(MKDIR) -p $(dir $@)
	$(EEGCC29_01) -S $(SDK_DMA_COMPILE_FLAGS) $(INCLUDE) $< -o $(@:.o=.s)
	$(EEAS296) -EL -G0 -Icode/include $(@:.o=.s) -o $@

$(OBJ_DIR)/sdk/scf/libscf.o: code/sdk/scf/libscf.c code/sdk/scf/libscf.h Makefile | ee-gcc29-01
	@$(MKDIR) -p $(dir $@)
	$(EEGCC29_01) -S $(SDK_DMA_COMPILE_FLAGS) $(INCLUDE) $< -o $(@:.o=.s)
	$(EEAS296) -EL -G0 -Icode/include $(@:.o=.s) -o $@

$(OBJ_DIR)/sdk/pad/libpad.o: code/sdk/pad/libpad.c code/sdk/pad/libpad.h Makefile | ee-gcc29-01
	@$(MKDIR) -p $(dir $@)
	$(EEGCC29_01) -S $(SDK_DMA_COMPILE_FLAGS) $(INCLUDE) $< -o $(@:.o=.s)
	$(EEAS296) -EL -G0 -Icode/include $(@:.o=.s) -o $@

$(OBJ_DIR)/sdk/mc/libmc.o: code/sdk/mc/libmc.c code/sdk/mc/libmc.h Makefile | ee-gcc29-01
	@$(MKDIR) -p $(dir $@)
	$(EEGCC29_01) -S $(SDK_DMA_COMPILE_FLAGS) $(INCLUDE) $< -o $(@:.o=.s)
	$(EEAS296) -EL -G0 -Icode/include $(@:.o=.s) -o $@

# libkernel writes its string literals and switch tables to .rdata; each block fills
# a registered rodata slot (printfloat literals, _sceSnprintf and _sceFs_Rcv_Intr tables).
$(OBJ_DIR)/sdk/kernel/libkernel.o: code/sdk/kernel/libkernel.c code/sdk/kernel/libkernel.h $(TOOLS)/sdk_rodata_sections.py $(TOOLS)/sdk_asm_compat.py Makefile | ee-gcc29-01
	@$(MKDIR) -p $(dir $@)
	$(EEGCC29_01) -S $(SDK_DMA_COMPILE_FLAGS) $(INCLUDE) $< -o $(@:.o=.s)
	$(PYTHON) $(TOOLS)/sdk_rodata_sections.py $(@:.o=.s)
	$(PYTHON) $(TOOLS)/sdk_asm_compat.py $(@:.o=.s)
	$(EEAS296) -EL -G0 -Icode/include $(@:.o=.s) -o $@
	$(CROSS)-objcopy --rename-section .rodata=.kerneldata_printfloat $@

# SDK networking/localization probes match SCE 2.96 with default alignment.
# Keep this independent of Medius's minimal alignment and SVO3's size flags.
SDK_COMPILE_FLAGS = -G0 -O2 -fno-builtin -fno-common -ffunction-sections
SDK_AS_FLAGS = -EL -G0 -g -Icode/include
ifeq ($(ALLOW_NONMATCHING),1)
    SDK_COMPILE_FLAGS += -DALLOW_NONMATCHING
endif

$(OBJ_DIR)/sdk/%.o: code/sdk/%.c
	@$(MKDIR) -p $(dir $@)
	$(EEGCC296) -S $(SDK_COMPILE_FLAGS) $(INCLUDE) $< -o $(@:.o=.s)
	$(EEAS296) $(SDK_AS_FLAGS) $(@:.o=.s) -o $@

# Level code images (config/levels/levels.txt). Each image is the game relinked for a
# group of levels; LEVEL selects one, e.g. `make level-split level LEVEL=mp`.
LEVEL ?= mp
LEVEL_SOURCE = $(shell awk '$$1 == "$(LEVEL)" { print $$2 }' config/levels/levels.txt)
LEVEL_CONFIG = config/levels/$(LEVEL)
LEVEL_BUILD = $(BUILD_DIR)/levels/$(LEVEL)
LEVEL_OVERLAY = $(ASSETS)/levels/$(LEVEL_SOURCE)/code/overlay.elf
LEVEL_TARGET = $(LEVEL_BUILD)/$(LEVEL).elf
# The image's entry point, read from the retail overlay's ELF header.
LEVEL_ENTRY = 0x$(strip $(shell od -An -tx4 -j24 -N4 $(LEVEL_OVERLAY)))
# The split writes the linker script; its object list is only known afterwards.
LEVEL_ASM_OBJS = $(shell [ -f $(LEVEL_BUILD)/$(LEVEL).ld ] && grep -o '$(LEVEL_BUILD)/[^ ]*\.o' $(LEVEL_BUILD)/$(LEVEL).ld | sort -u)
# Boot files whose compiled boot object replaces the image's assembly (reuse.txt).
LEVEL_REUSE = $(shell [ -f $(LEVEL_CONFIG)/reuse.txt ] && sed -e 's/\#.*//' $(LEVEL_CONFIG)/reuse.txt | awk 'NF { print $$1 }')
# Pieces built from level-only C++ (code/game/levels/<image>/<piece>.cpp; tools/level_sources.py).
LEVEL_SRC_DIR = code/game/levels/$(LEVEL)
LEVEL_SOURCES = $(shell [ -d $(LEVEL_SRC_DIR) ] && cd $(LEVEL_SRC_DIR) && $(FIND) . -name '*.cpp' | sed -e 's|^\./||' -e 's|\.cpp$$||')
LEVEL_SRC_OBJS = $(LEVEL_SOURCES:%=$(LEVEL_BUILD)/src/%.o)
# Code two or more level images share (code/game/levels/shared/<piece>.cpp, SHARED lines).
LEVEL_SHARED_DIR = code/game/levels/shared
LEVEL_SHARED = $(shell [ -d $(LEVEL_SHARED_DIR) ] && cd $(LEVEL_SHARED_DIR) && $(FIND) . -name '*.cpp' | sed -e 's|^\./||' -e 's|\.cpp$$||')
LEVEL_SHARED_OBJS = $(LEVEL_SHARED:%=build/levels/shared/src/%.o)
ifneq ($(strip $(LEVEL_REUSE) $(LEVEL_SOURCES)),)
LEVEL_LD = $(LEVEL_BUILD)/$(LEVEL)_link.ld
LEVEL_SYMBOLS = $(foreach k,replaced inferred text data resident,-T $(LEVEL_BUILD)/link_$(k).ld)
else
LEVEL_LD = $(LEVEL_BUILD)/$(LEVEL).ld
LEVEL_SYMBOLS =
endif
LEVEL_OBJS = $(filter-out $(LEVEL_REUSE:%=$(LEVEL_BUILD)/asm/%.o) $(LEVEL_SOURCES:%=$(LEVEL_BUILD)/asm/%.o),$(LEVEL_ASM_OBJS)) \
	$(LEVEL_REUSE:%=$(LEVEL_BUILD)/reuse/%.o) $(LEVEL_SRC_OBJS) $(LEVEL_SOURCES:%=$(LEVEL_BUILD)/auto/%.o)
# Level sources' INCLUDE_ASM functions are assembled by ee-as, as for boot game objects.
LEVEL_SRC_AS = $(PS2DEV_DIR)/ee/bin/ee-as -EL -G8 -no-pad-sections -Icode/include

# Regenerate the image's split config from the overlay's section headers and its names.
level-config: level-names
	$(PYTHON) $(TOOLS)/level_config.py --assets $(ASSETS) $(LEVEL)

# Regenerate the image's symbol files from the boot symbols and config/levels/names.txt.
level-names:
	$(PYTHON) $(TOOLS)/level_names.py --assets $(ASSETS) apply $(LEVEL)

level-split: level-config
	@$(MKDIR) -p $(LEVEL_BUILD)
	$(PYTHON) $(TOOLS)/elf_to_rom.py $(LEVEL_OVERLAY) $(LEVEL_CONFIG)/overlay.yaml $(LEVEL_BUILD)/$(LEVEL).rom
	$(PYTHON) $(TOOLS)/split_dl.py $(LEVEL_CONFIG)/overlay.yaml
	$(PYTHON) $(TOOLS)/level_sources.py asm $(LEVEL) $(LEVEL_BUILD) $(LEVEL_OVERLAY) $(LEVEL_SRC_AS)

# Write or update the level sources of every image (code/game/levels/<image>/) and the shared
# sources (code/game/levels/shared/), after level-split of every image; C is never touched.
# Run level-split again afterwards for images with new sources, so they get their assembly.
level-sources:
	$(PYTHON) $(TOOLS)/level_sources.py init $(ASSETS)

level: $(LEVEL_TARGET)

# Compare the bytes loaded into memory with the retail overlay.
level-check: $(LEVEL_TARGET)
	$(PYTHON) $(TOOLS)/compare_elf.py --loaded-only --allow $(LEVEL_BUILD)/nonmatching.txt $(LEVEL_OVERLAY) $(LEVEL_TARGET)

$(LEVEL_TARGET): $(LEVEL_OBJS) $(LEVEL_LD)
	$(CROSS)-ld -EL -G0 -z muldefs -z max-page-size=0x1000 --no-warn-mismatch --no-check-sections --defsym=_gp=0x22597F -e $(LEVEL_ENTRY) $(LEVEL_SYMBOLS) -T $(LEVEL_BUILD)/undefined_funcs_auto.txt -T $(LEVEL_BUILD)/undefined_syms_auto.txt -T $(LEVEL_LD) -Map $(LEVEL_BUILD)/$(LEVEL).map $(LEVEL_OBJS) -o $@

# Swap reused boot objects into the linker script and convert the image's symbols.
$(LEVEL_BUILD)/$(LEVEL)_link.ld: $(LEVEL_BUILD)/$(LEVEL).ld $(wildcard $(LEVEL_CONFIG)/reuse.txt) $(TOOLS)/level_link.py $(TOOLS)/level_sources.py $(LEVEL_CONFIG)/symbols_text.txt $(LEVEL_REUSE:%=$(OBJ_DIR)/%.o) $(LEVEL_SRC_OBJS)
	$(PYTHON) $(TOOLS)/level_link.py $(LEVEL) $(LEVEL_BUILD) $(CROSS)-objdump $(LEVEL_OVERLAY) $(LEVEL_SRC_AS)

# level_link.py writes the renamed copies of the reused objects with the script.
$(LEVEL_REUSE:%=$(LEVEL_BUILD)/reuse/%.o): $(LEVEL_LD) ;
# Level sources' left-out functions (the same as boot), from boot's compiled code or the split.
$(LEVEL_SOURCES:%=$(LEVEL_BUILD)/auto/%.o): $(LEVEL_LD) ;

# A level source compiles like a boot game object; its INCLUDE_ASM files come from level-split.
# (GAME_SN_DEPS is defined further down, after this rule is read.)
$(LEVEL_BUILD)/src/%.o: $(LEVEL_SRC_DIR)/%.cpp $(LEVEL_BUILD)/asm/%.s Makefile code/include/game_section.h $(TOOLS)/game_asm_parts.py $(TOOLS)/game_fix_symtab.py
	$(GAME_SN_RECIPE)

# level_asm.py keeps data in .text that the R5900 assembler rejects as raw bytes.
$(LEVEL_BUILD)/asm/%.o: $(LEVEL_BUILD)/asm/%.s $(TOOLS)/level_asm.py
	$(PYTHON) $(TOOLS)/level_asm.py $< $@ $(CROSS)-as $(INCLUDE) -EL -no-pad-sections -march=5900 -mabi=eabi

elf: $(TARGET)

ps2dev:
	@if [ ! -f "$(PS2DEV_DIR)/ee/bin/ee-gcc" ]; then \
		echo "[Project RYNO] Downloading ps2dev v1.2.0..."; \
		curl -L -o /tmp/ps2dev.tar.gz https://github.com/ps2dev/ps2dev/releases/download/v1.2.0/ps2dev-ubuntu-latest.tar.gz && \
		$(MKDIR) -p $(PS2DEV_DIR) && \
		tar -xzf /tmp/ps2dev.tar.gz -C $(PS2DEV_DIR) --strip-components=1 && \
		rm /tmp/ps2dev.tar.gz && \
		echo "[Project RYNO] ps2dev installed."; \
	fi

ee-gcc296: ps2dev
	@if [ ! -f "$(EEGCC296_DIR)/ee296_statshim.so" ]; then \
		echo "[Project RYNO] Downloading SCE ee-gcc 2.96..."; \
		curl -L -o /tmp/ee-gcc2.96.tar.xz $(EEGCC296_URL) && \
		$(MKDIR) -p $(EEGCC296_DIR) && \
		tar -xJf /tmp/ee-gcc2.96.tar.xz -C $(EEGCC296_DIR) && \
		rm /tmp/ee-gcc2.96.tar.xz && \
		gcc -m32 -shared -fPIC -O2 -o $(EEGCC296_DIR)/ee296_statshim.so $(TOOLS)/ee296_statshim.c && \
		echo "[Project RYNO] ee-gcc 2.96 installed."; \
	fi

ee-gcc29: ee-gcc296
	@if [ ! -f "$(EEGCC29_DIR)/bin/ee-gcc" ]; then \
		echo "[Project RYNO] Downloading SCE ee-gcc 2.9-990721..."; \
		curl -fL -o /tmp/ee-gcc2.9-990721.tar.xz $(EEGCC29_URL) && \
		echo "$(EEGCC29_SHA256)  /tmp/ee-gcc2.9-990721.tar.xz" | sha256sum -c - && \
		$(MKDIR) -p $(EEGCC29_DIR) && \
		$(PYTHON) -c 'import tarfile; tarfile.open("/tmp/ee-gcc2.9-990721.tar.xz").extractall("$(EEGCC29_DIR)", filter="data")'; \
	fi

ee-gcc29-01: ee-gcc296
	@if [ ! -f "$(EEGCC29_01_DIR)/bin/ee-gcc" ]; then \
		curl -fL -o /tmp/ee-gcc2.9-991111-01.tar.xz $(EEGCC29_01_URL) && \
		echo "$(EEGCC29_01_SHA256)  /tmp/ee-gcc2.9-991111-01.tar.xz" | sha256sum -c - && \
		$(MKDIR) -p $(EEGCC29_01_DIR) && \
		$(PYTHON) -c 'import tarfile; tarfile.open("/tmp/ee-gcc2.9-991111-01.tar.xz").extractall("$(EEGCC29_01_DIR)", filter="data")'; \
	fi

ee-gcc32: ee-gcc296
	@if [ ! -f "$(EEGCC32_DIR)/bin/ee-gcc" ]; then \
		curl -fL -o /tmp/ee-gcc3.2-040921.tar.xz $(EEGCC32_URL) && \
		echo "$(EEGCC32_SHA256)  /tmp/ee-gcc3.2-040921.tar.xz" | sha256sum -c - && \
		$(MKDIR) -p $(EEGCC32_DIR) && \
		$(PYTHON) -c 'import tarfile; tarfile.open("/tmp/ee-gcc3.2-040921.tar.xz").extractall("$(EEGCC32_DIR)", filter="data")'; \
	fi

ee-gcc-sn136:
	@if [ ! -f "$(EESN136_DIR)/bin/ee-gcc.exe" ]; then \
		curl -fL -o /tmp/ee-gcc2.95.3-136.tar.gz $(EESN136_URL) && \
		echo "$(EESN136_SHA256)  /tmp/ee-gcc2.95.3-136.tar.gz" | sha256sum -c - && \
		$(MKDIR) -p $(EESN136_DIR) && \
		$(PYTHON) -c 'import tarfile; tarfile.open("/tmp/ee-gcc2.95.3-136.tar.gz").extractall("$(EESN136_DIR)", filter="data")'; \
	fi
	@if [ ! -f "$(WIBO)" ]; then \
		curl -fL -o /tmp/ryno-wibo-1.2.0 $(WIBO_URL) && \
		echo "$(WIBO_SHA256)  /tmp/ryno-wibo-1.2.0" | sha256sum -c - && \
		install -m 755 /tmp/ryno-wibo-1.2.0 $(WIBO); \
	fi

dump:
ifndef iso
	$(error ISO is not set. Usage: make dump iso='/isos/SCUS_974.65.Ratchet Deadlocked.iso')
endif
	$(RATCHET_CLI) map export-executables --game DL --input "$(iso)" --output "$(ASSETS)" --boot-elf "$(CURDIR)/$(TARGET)" --output-iso "$(CURDIR)/$(BUILD_DIR)/new_$(GAME).iso"

rom: ps2dev ee-gcc296
	@echo "[Project RYNO] Extracting ROM only..."
	$(PYTHON) $(TOOLS)/elf_to_rom.py $(ASSETS)/boot.elf $(CONFIG)/$(BASENAME).yaml $(CONFIG)/$(BASENAME).rom

split:
	$(PYTHON) $(TOOLS)/split_dl.py $(CONFIG)/$(BASENAME).yaml

iso: elf
	$(RATCHET_CLI) map build-boot --config "$(CLI_CONFIG)"

# Clean all but .rom for quick rebuild
clean:
	rm -rf build
	rm -rf code/asm
	rm -rf include
	rm -rf cache
	rm -rf config/$(BASENAME).d
	rm -rf config/$(BASENAME).ld

# start from scratch
full-clean: clean
	rm -rf config/$(BASENAME).rom
	
$(TARGET): $(OBJS) $(CONFIG)/$(BASENAME).ld $(CONFIG)/decompiled_functions.yaml $(CONFIG)/gui_gp_aliases.txt $(TOOLS)/gen_matching_symbols.py
	@$(MKDIR) -p $(dir $@)
	@$(PYTHON) $(TOOLS)/gen_matching_symbols.py --decompiled $(CONFIG)/decompiled_functions.yaml $(CONFIG)/symbols_core.text.txt $(CONFIG)/gui_gp_aliases.txt code/asm/matchings code/asm/nonmatchings > $(BUILD_DIR)/matching_symbols_auto.txt
	$(CROSS)-strip -x -N dummy-symbol-name $(OBJS)
	$(CROSS)-ld -EL -G0 -z muldefs -z max-page-size=0x1000 --no-warn-mismatch --no-check-sections --defsym=_gp=0x22597F -e $(ELF_ENTRYPOINT) -T $(BUILD_DIR)/undefined_funcs_auto.txt -T $(BUILD_DIR)/undefined_syms_auto.txt -T $(BUILD_DIR)/matching_symbols_auto.txt -T $(CONFIG)/$(BASENAME).ld -Map build/$(BASENAME).map $(OBJS) -o $@
	$(PYTHON) $(TOOLS)/patch_elf_runtime_headers.py $@

$(OBJ_DIR)/%.o: code/%.s
	@$(MKDIR) -p $(dir $@)
	$(PYTHON) $(TOOLS)/asm_preprocess.py $< | $(CROSS)-as $(INCLUDE) -EL -no-pad-sections -march=5900 -mabi=eabi - -o $@

$(OBJ_DIR)/%.o: code/%.c
	@$(MKDIR) -p $(dir $@)
	$(EEGCC) -c $(COMMON_COMPILE_FLAGS) $(INCLUDE) $< -o $@

# Historical fdlibm profile. The -991111-01 archive emits the retail div.s workaround;
# -991111a reports the same version but produces different float instructions.
LIBM_COMPILE_FLAGS = -G0 -O2 -fno-builtin
LIBM_HEADERS = -include $(PS2DEV_DIR)/ee/ee/include/sys/types.h -Icode/newlib/libm/upstream/common -isystem $(PS2DEV_DIR)/ee/ee/include -isystem $(PS2DEV_DIR)/ee/lib/gcc-lib/ee/3.2.3/include
LIBM_MATCHED_OBJS = $(OBJ_DIR)/newlib/libm/math/e_fmod.o $(OBJ_DIR)/newlib/libm/math/e_pow.o $(OBJ_DIR)/newlib/libm/math/e_sqrt.o $(OBJ_DIR)/newlib/libm/math/ef_exp.o $(OBJ_DIR)/newlib/libm/math/ef_log.o $(OBJ_DIR)/newlib/libm/math/ef_log10.o $(OBJ_DIR)/newlib/libm/math/ef_pow.o $(OBJ_DIR)/newlib/libm/math/ef_rem_pio2.o $(OBJ_DIR)/newlib/libm/math/ef_sqrt.o $(OBJ_DIR)/newlib/libm/math/kf_cos.o $(OBJ_DIR)/newlib/libm/math/kf_rem_pio2.o $(OBJ_DIR)/newlib/libm/math/kf_sin.o $(OBJ_DIR)/newlib/libm/common/s_copysign.o $(OBJ_DIR)/newlib/libm/math/s_fabs.o $(OBJ_DIR)/newlib/libm/common/s_finite.o $(OBJ_DIR)/newlib/libm/math/s_isnan.o $(OBJ_DIR)/newlib/libm/common/s_matherr.o $(OBJ_DIR)/newlib/libm/common/s_scalbn.o $(OBJ_DIR)/newlib/libm/math/sf_ceil.o $(OBJ_DIR)/newlib/libm/common/sf_copysign.o $(OBJ_DIR)/newlib/libm/math/sf_cos.o $(OBJ_DIR)/newlib/libm/math/sf_fabs.o $(OBJ_DIR)/newlib/libm/common/sf_finite.o $(OBJ_DIR)/newlib/libm/math/sf_floor.o $(OBJ_DIR)/newlib/libm/math/sf_isnan.o $(OBJ_DIR)/newlib/libm/common/sf_scalbn.o $(OBJ_DIR)/newlib/libm/math/w_fmod.o $(OBJ_DIR)/newlib/libm/math/w_pow.o $(OBJ_DIR)/newlib/libm/math/w_sqrt.o $(OBJ_DIR)/newlib/libm/math/wf_asin.o $(OBJ_DIR)/newlib/libm/math/wf_exp.o $(OBJ_DIR)/newlib/libm/math/wf_log.o $(OBJ_DIR)/newlib/libm/math/wf_log10.o $(OBJ_DIR)/newlib/libm/math/wf_pow.o $(OBJ_DIR)/newlib/libm/math/wf_sqrt.o $(OBJ_DIR)/newlib/libm/common/s_rint.o $(OBJ_DIR)/newlib/libm/math/ef_asin.o
LIBM_DATA_OBJS = $(OBJ_DIR)/newlib/libm/math/e_fmod.o $(OBJ_DIR)/newlib/libm/math/e_pow.o $(OBJ_DIR)/newlib/libm/math/ef_exp.o $(OBJ_DIR)/newlib/libm/math/ef_log.o $(OBJ_DIR)/newlib/libm/math/ef_log10.o $(OBJ_DIR)/newlib/libm/math/ef_pow.o $(OBJ_DIR)/newlib/libm/math/ef_rem_pio2.o $(OBJ_DIR)/newlib/libm/math/kf_rem_pio2.o $(OBJ_DIR)/newlib/libm/common/s_scalbn.o $(OBJ_DIR)/newlib/libm/math/w_fmod.o $(OBJ_DIR)/newlib/libm/math/w_pow.o $(OBJ_DIR)/newlib/libm/math/w_sqrt.o $(OBJ_DIR)/newlib/libm/math/wf_asin.o $(OBJ_DIR)/newlib/libm/math/wf_exp.o $(OBJ_DIR)/newlib/libm/math/wf_log.o $(OBJ_DIR)/newlib/libm/math/wf_log10.o $(OBJ_DIR)/newlib/libm/math/wf_pow.o $(OBJ_DIR)/newlib/libm/math/wf_sqrt.o $(OBJ_DIR)/newlib/libm/common/s_rint.o
$(LIBM_MATCHED_OBJS): $(OBJ_DIR)/newlib/libm/%.o: code/newlib/libm/%.c code/newlib/libm/upstream/%.c code/newlib/libm/upstream/common/fdlibm.h $(TOOLS)/drop_unused_rodata.py Makefile | ee-gcc29-01
	@$(MKDIR) -p $(dir $@)
	$(EEGCC29_01) -S $(LIBM_COMPILE_FLAGS) $(LIBM_HEADERS) $(INCLUDE) $< -o $(@:.o=.s)
	$(EEAS29_01) -EL -G0 $(@:.o=.s) -o $@
	$(CROSS)-strip -x -N dummy-symbol-name $@
	$(if $(filter $@,$(LIBM_DATA_OBJS)),$(CROSS)-objcopy --rename-section .rodata=.libmdata_$(notdir $*) $@,$(PYTHON) $(TOOLS)/drop_unused_rodata.py $@ --objcopy $(CROSS)-objcopy)

$(OBJ_DIR)/989snd/ee/989snd.o: code/989snd/ee/989snd.c code/989snd/ee/989snd.h Makefile $(TOOLS)/sound_loop_compat.py | ee-gcc-sn136
	@$(MKDIR) -p $(dir $@)
	$(EESN136) -S $(SOUND_COMPILE_FLAGS) $(INCLUDE) $< -o $(@:.o=.s)
	$(PYTHON) $(TOOLS)/sound_loop_compat.py $(@:.o=.s) $(@:.o=.compat.s)
	$(EEAS_SN136) $(SOUND_AS_FLAGS) $(@:.o=.compat.s) -o $@

$(OBJ_DIR)/svo3/%.o: code/svo3/%.cpp
	@$(MKDIR) -p $(dir $@)
	$(EEGXX296) -S $(SVO3_COMPILE_FLAGS) $(INCLUDE) $< -o $(@:.o=.s)
	$(PYTHON) $(TOOLS)/svo3_rodata_sections.py $(@:.o=.s)
	$(EEAS296) $(SVO3_AS_FLAGS) $(@:.o=.s) -o $@

$(OBJ_DIR)/iksemel/%.o: code/iksemel/%.c
	@$(MKDIR) -p $(dir $@)
	$(EEGCC296) -S $(IKSEMEL_COMPILE_FLAGS) $(INCLUDE) $< -o $(@:.o=.s)
	$(PYTHON) $(TOOLS)/svo3_rodata_sections.py $(@:.o=.s)
	$(EEAS296) $(IKSEMEL_AS_FLAGS) $(@:.o=.s) -o $@

# Game objects are SN ProDG GCC 2.95.3 v1.36 (see DOCS/libraries/GAME.md). Objects join this list one at a
# time once their functions have registered slots; all others stay assembly-only through the generic rule.
GAME_SN_NAMES = update/moby112 update/moby428 update/moby6298 update/moby7257 update/moby6295 update/moby639 update/moby6736 update/moby122 update/moby1007 update/moby7326 update/moby9479 update/moby9450 update/moby8374 update/moby4236 update/moby357 update/moby167 update/camera5 update/camera0 update/camera4 update/moby3137 update/moby3303 update/moby3709 update/moby4231 update/moby4234 update/moby4244 update/moby4246 update/moby4249 update/moby4261 update/moby4265 update/moby5025 update/moby6244 update/moby6249 update/moby6908 update/moby775 update/moby8076 update/moby8244 update/moby8263 update/moby8299 update/moby8340 update/moby8439 update/moby8454 update/moby9454 update/moby9456 update/moby9475 update/moby9532 update/moby9738 update/moby9747 update/moby9923 effects boot_loader pause mathutil actuator bloaders config_util dead_reckon gameglobals gearmenu group_control init initonce lights menu missionload mobyupd mode mode_level movieoverlay navsyslocal puzzle space tables tfragfunc tuning update wad widget FXRegistry FXUtil bootutil credits draw2d fs fs_handlers globals hud memcard mobyproc bmain framebuf freeze missionfunc pad skyfunc stats transitionfunc transitionmulti update_core vendor camera fonts help iopload mcstate mobyanim_c mobyutil move music navsysglobal posteffects vuchain weapons draw mobyfunc transition stream sound loaders partupd chunk ubersound stash fastfunc tfragproc skyproc collproc partproc shrubproc tieproc cmecpu corefunc mathfunc_asm permcb miscproc mobyanim shadowproc postcpu widgetasm not_labeled mathfunc path FXSpawn tiefunc astrm/ee/src/astrm astrm/ee/src/gadgetcache guber/GadgetBox guber/Guber guber/GuberEvent guber/GuberFunc guber/GuberMoby guber/Hero guber/LevelBox guber/LocalHero guber/Master guber/MessageHandlers guber/Team guber/GameController guber/Vehicle guber/HeroTransitions guber/HeroBehavior guber/HeroInitBodyState guber/Targeting water quad shadow fpsmode snow_c npc gui/behaviors gui/mathUtil gui/memoryManagement movie/audiodec movie/disp movie/movie movie/read movie/readbuf movie/strfile movie/vibuf movie/videodec movie/vobuf network/ss_poweroff network/nwInit network/nwMessages network/nwMGCL network/nwAudioUtil network/nwVoice network/nellymoser_wrapper network/nwObjects network/nw network/nwMediusCallbacks ige/behaviors/iBehavior ige/behaviors/KeyFramerBehavior2f ige/behaviors/TimeLine ige/core/Canvas ige/core/Channels ige/core/Engine ige/core/GarbageCollector ige/core/GuiState ige/core/iObject ige/core/Panel ige/deserializers/deserializers ige/driver/ps2driver/hardware ige/driver/ps2driver/rectangles ige/driver/ps2driver/renderstate ige/driver/ps2driver/ScreenDefs ige/Events/Event ige/Events/EventQue ige/facadeapi/facadeApi ige/frames/Frame ige/frames/FrameContainer ige/frames/Widget3d ige/frames/WidgetHollowRectangle ige/frames/WidgetRectangle ige/frames/WidgetText ige/frames/WidgetTextArea ige/memory/ConstantBlockSize ige/mixins/Lockable projectgui/guicutscene projectgui/boot/bootlanguages projectgui/controls/ctlbox projectgui/guipib projectgui/controls/ctllist projectgui/guiapi projectgui/guihud projectgui/guimain projectgui/guimenu projectgui/guisupport projectgui/hud/hudammo projectgui/hud/hudbolt projectgui/hud/hudbosshealth projectgui/hud/hudbot projectgui/hud/hudcomplete projectgui/hud/hudflyby projectgui/hud/hudhealth projectgui/hud/hudinfo projectgui/hud/hudmpnode projectgui/hud/hudmpscore projectgui/hud/hudradar projectgui/menu/dialogdifficulty projectgui/menu/menuarena projectgui/menu/menuaudiovisual projectgui/menu/menubotvendor projectgui/menu/menucardviewer projectgui/menu/menucharacters projectgui/menu/menucheats projectgui/menu/menucinematics projectgui/menu/menuconceptart projectgui/menu/menucontrols projectgui/menu/menucontrolview projectgui/menu/menuequipment projectgui/menu/menuhelplog projectgui/menu/menuleaderboard projectgui/menu/menuload projectgui/menu/menumain projectgui/menu/menumission projectgui/menu/menumoves projectgui/menu/menuplanet projectgui/menu/menurobotcutaways projectgui/menu/menuskills projectgui/menu/menuskinscreen projectgui/menu/menustats projectgui/menu/menuvendor projectgui/menu/menuweapon projectgui/pausemode/pausemode projectgui/projectgui projectgui/boot/bootcampaign projectgui/boot/bootmain projectgui/boot/bootmemcard projectgui/hud/hudmpinfo projectgui/projectdatasources projectgui/hud/hudmpvote projectgui/pausemode/memcardcontrol
$(OBJ_DIR)/game/projectgui/guihud.o $(OBJ_DIR)/game/projectgui/guimain.o $(OBJ_DIR)/game/projectgui/guisupport.o $(OBJ_DIR)/game/projectgui/hud/hudammo.o $(OBJ_DIR)/game/projectgui/hud/hudbolt.o $(OBJ_DIR)/game/projectgui/hud/hudcomplete.o $(OBJ_DIR)/game/projectgui/hud/hudinfo.o $(OBJ_DIR)/game/projectgui/hud/hudmpscore.o $(OBJ_DIR)/game/projectgui/hud/hudradar.o $(OBJ_DIR)/game/projectgui/menu/dialogdifficulty.o $(OBJ_DIR)/game/projectgui/menu/menuarena.o $(OBJ_DIR)/game/projectgui/menu/menuaudiovisual.o $(OBJ_DIR)/game/projectgui/menu/menubotvendor.o $(OBJ_DIR)/game/projectgui/menu/menucardviewer.o $(OBJ_DIR)/game/projectgui/menu/menucharacters.o $(OBJ_DIR)/game/projectgui/menu/menucheats.o $(OBJ_DIR)/game/projectgui/menu/menucinematics.o $(OBJ_DIR)/game/projectgui/menu/menuconceptart.o $(OBJ_DIR)/game/projectgui/menu/menucontrols.o $(OBJ_DIR)/game/projectgui/menu/menucontrolview.o $(OBJ_DIR)/game/projectgui/menu/menuequipment.o $(OBJ_DIR)/game/projectgui/menu/menuhelplog.o $(OBJ_DIR)/game/projectgui/menu/menuleaderboard.o $(OBJ_DIR)/game/projectgui/menu/menuload.o $(OBJ_DIR)/game/projectgui/menu/menumission.o $(OBJ_DIR)/game/projectgui/menu/menuplanet.o $(OBJ_DIR)/game/projectgui/menu/menurobotcutaways.o $(OBJ_DIR)/game/projectgui/menu/menuskills.o $(OBJ_DIR)/game/projectgui/menu/menuskinscreen.o $(OBJ_DIR)/game/projectgui/menu/menustats.o $(OBJ_DIR)/game/projectgui/menu/menuvendor.o: code/game/projectgui/screenstate.h
GAME_COMPILE_FLAGS = -G8 -O2 -g -fopt-stack -mno-check-zero-division -fno-exceptions -mvu0-use-vf0-vf31
$(OBJ_DIR)/game/projectgui/guipib.o $(OBJ_DIR)/game/projectgui/projectdatasources.o: code/game/projectgui/imagebuffer.h
$(OBJ_DIR)/game/projectgui/guimain.o: code/game/projectgui/guimain.h
$(OBJ_DIR)/game/projectgui/boot/bootmain.o $(OBJ_DIR)/game/projectgui/boot/bootcampaign.o $(OBJ_DIR)/game/projectgui/boot/bootlanguages.o: code/game/projectgui/boot/bootlanguages.h
$(OBJ_DIR)/game/projectgui/controls/ctlbox.o $(OBJ_DIR)/game/projectgui/controls/ctllist.o: code/game/projectgui/controls/ctlbox.h
# movie/videodec retail was built without the VU0 register-class flag; decBs0 needs default $2/$3 allocation.
$(OBJ_DIR)/game/movie/videodec.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
EEAS_SNAS136 = $(WIBO) $(EESN136_DIR)/lib/gcc-lib/ee/2.95.3/Ps2EeAs.exe
GAME_SN_OBJS = $(GAME_SN_NAMES:%=$(OBJ_DIR)/game/%.o)
# These vector routines need the C front end's register allocation.
GAME_SN_C_NAMES = bmainTransitionFX chunkPivot
GAME_SN_C_OBJS = $(GAME_SN_C_NAMES:%=$(OBJ_DIR)/game/%.o)
$(OBJ_DIR)/game/update/moby9747.o $(OBJ_DIR)/game/update/moby9923.o: code/game/update/rocket.h
$(OBJ_DIR)/game/update/moby5025.o $(OBJ_DIR)/game/update/moby8076.o $(OBJ_DIR)/game/update/moby9532.o: code/game/update/sphereDamage.h
$(OBJ_DIR)/game/update/moby5025.o $(OBJ_DIR)/game/update/moby8076.o $(OBJ_DIR)/game/update/moby9532.o $(OBJ_DIR)/game/update/moby4265.o $(OBJ_DIR)/game/update/moby6249.o: code/game/update/collDamIn.h
$(OBJ_DIR)/game/update/moby4249.o $(OBJ_DIR)/game/update/moby8340.o: code/game/update/mineVars.h
$(OBJ_DIR)/game/update/moby4249.o: code/game/sound.h code/game/update/sphereDamage.h code/game/update/collDamIn.h
$(OBJ_DIR)/game/update/moby4249.o $(OBJ_DIR)/game/update/moby8244.o $(OBJ_DIR)/game/update/moby9456.o: code/game/update/stickVars.h
$(OBJ_DIR)/game/update/moby4231.o $(OBJ_DIR)/game/update/moby4234.o $(OBJ_DIR)/game/update/moby4261.o $(OBJ_DIR)/game/update/moby8454.o: code/game/update/shotVector.h
$(OBJ_DIR)/game/update/camera5.o $(OBJ_DIR)/game/update/moby8263.o $(OBJ_DIR)/game/update/moby6298.o $(OBJ_DIR)/game/update/moby7257.o $(OBJ_DIR)/game/update/moby357.o: code/game/update/fxuEuler.h
$(OBJ_DIR)/game/update/moby4265.o $(OBJ_DIR)/game/update/moby8263.o: code/game/update/vectorRadius.h
$(GAME_SN_OBJS): code/include/game_vu0.h code/game/mathfunc_inline.h
$(GAME_SN_C_OBJS): code/include/game_vu0.h code/game/vector.h code/game/mobyutil.h code/game/draw.h
$(OBJ_DIR)/game/bmainTransitionFX.o: code/game/partfunc.h
$(OBJ_DIR)/game/boot_loader.o: code/game/boot.h
GAME_SN_SOURCE = $(filter code/game/%.cpp code/game/%.c,$^)
$(GAME_SN_OBJS): $(OBJ_DIR)/game/%.o: code/game/%.cpp
$(GAME_SN_C_OBJS): $(OBJ_DIR)/game/%.o: code/game/%.c
# Compiles the C/C++ of one game object (GAME_SN_SOURCE) to $(@:.o=.cpp.o).
define GAME_SN_COMPILE
@$(MKDIR) -p $(dir $@)
$(EESN136) -x $(if $(filter %.c,$(GAME_SN_SOURCE)),c,c++) -S $(GAME_COMPILE_FLAGS) $(filter-out @stackargs,$(shell sed -n 's|^// GAME_EXTRA_FLAGS: ||p' $(GAME_SN_SOURCE))) $(INCLUDE) -Icode/game $(GAME_SN_SOURCE) -o $(@:.o=.s)
$(if $(findstring @stackargs,$(shell sed -n 's|^// GAME_EXTRA_FLAGS: ||p' $(GAME_SN_SOURCE))),$(PYTHON) $(TOOLS)/stack_args.py $(@:.o=.s) $(@:.o=.s),)
$(PYTHON) $(TOOLS)/svo3_rodata_sections.py $(@:.o=.s)
$(PYTHON) $(TOOLS)/sound_loop_compat.py --likely $(@:.o=.s) $(@:.o=.compat.s)
$(EEAS_SNAS136) $(or $(GAME_SN_AS_G),-G8) -Icode/include -o $(@:.o=.cpp.o) $(@:.o=.compat.s)
$(PYTHON) $(TOOLS)/game_fix_symtab.py $(@:.o=.cpp.o)
endef
# Compiles one game object (GAME_SN_SOURCE) to $@ with its INCLUDE_ASM functions; shared by
# boot and level sources.
define GAME_SN_RECIPE
$(GAME_SN_COMPILE)
$(PYTHON) $(TOOLS)/game_asm_parts.py $(GAME_SN_SOURCE) $(@:.o=.asm.s) $(@:.o=.s)
$(PS2DEV_DIR)/ee/bin/ee-as -EL -G8 -no-pad-sections -Icode/include $(@:.o=.asm.s) -o $(@:.o=.asm.o)
$(PYTHON) $(TOOLS)/game_fix_symtab.py $(@:.o=.asm.o)
$(CROSS)-ld -EL -r --no-warn-mismatch $(@:.o=.cpp.o) $(@:.o=.asm.o) $(filter %.part.o,$^) -o $@
endef
GAME_SN_DEPS = Makefile code/include/common.h code/include/types.h code/include/game_section.h $(TOOLS)/sound_loop_compat.py $(TOOLS)/stack_args.py $(TOOLS)/svo3_rodata_sections.py $(TOOLS)/game_asm_parts.py $(TOOLS)/game_fix_symtab.py
$(OBJ_DIR)/game/camera.o: $(OBJ_DIR)/game/camera_BlendCamsPosQuat.part.o $(OBJ_DIR)/game/handleCameraShake.part.o $(OBJ_DIR)/game/camera_UpdateHeroInfo.part.o $(OBJ_DIR)/game/cam_HandleHotspots.part.o $(OBJ_DIR)/game/camera_StartShake.part.o
$(OBJ_DIR)/game/camera_BlendCamsPosQuat.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/camera_BlendCamsPosQuat.part.o: code/game/camera_BlendCamsPosQuat.c $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/handleCameraShake.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/handleCameraShake.part.o: code/game/handleCameraShake.c $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/camera_UpdateHeroInfo.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/camera_UpdateHeroInfo.part.o: code/game/camera_UpdateHeroInfo.c $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/cam_HandleHotspots.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/cam_HandleHotspots.part.o: code/game/cam_HandleHotspots.c $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/camera_StartShake.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/camera_StartShake.part.o: code/game/camera_StartShake.c $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)

$(OBJ_DIR)/game/camera.o: $(OBJ_DIR)/game/cameraOrbit.part.o
$(OBJ_DIR)/game/cameraOrbit.part.o: code/game/cameraOrbit.c code/include/game_vu0.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)

$(OBJ_DIR)/game/fpsmode.o: $(OBJ_DIR)/game/fpsCamInit.part.o $(OBJ_DIR)/game/fpsCamReset.part.o $(OBJ_DIR)/game/fpsCamHandleExtension.part.o
$(OBJ_DIR)/game/mobyfunc.o: $(OBJ_DIR)/game/setMobyCollPill.part.o $(OBJ_DIR)/game/getMobyBangleVolume.part.o $(OBJ_DIR)/game/getMobyCornVerts.part.o $(OBJ_DIR)/game/getMobyJointMatrix.part.o $(OBJ_DIR)/game/processMobyTeamTexs.part.o $(OBJ_DIR)/game/drawMobysSetup.part.o $(OBJ_DIR)/game/moby2dDraw.part.o
$(OBJ_DIR)/game/fpsCamInit.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/fpsCamInit.part.o: code/game/fpsCamInit.c $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/fpsCamReset.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/fpsCamReset.part.o: code/game/fpsCamReset.c $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/fpsCamHandleExtension.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/fpsCamHandleExtension.part.o: code/game/fpsCamHandleExtension.c $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/setMobyCollPill.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/setMobyCollPill.part.o: code/game/setMobyCollPill.c $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/getMobyBangleVolume.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/getMobyBangleVolume.part.o: code/game/getMobyBangleVolume.c $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/getMobyCornVerts.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/getMobyCornVerts.part.o: code/game/getMobyCornVerts.c $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/getMobyJointMatrix.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/getMobyJointMatrix.part.o: code/game/getMobyJointMatrix.c $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/processMobyTeamTexs.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/processMobyTeamTexs.part.o: code/game/processMobyTeamTexs.c $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/drawMobysSetup.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/drawMobysSetup.part.o: code/game/drawMobysSetup.c $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/moby2dDraw.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/moby2dDraw.part.o: code/game/moby2dDraw.c $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)

$(OBJ_DIR)/game/guber/Hero.o: $(OBJ_DIR)/game/guber/resetHero.part.o $(OBJ_DIR)/game/guber/handleGadgetSwitching.part.o $(OBJ_DIR)/game/guber/handleDamage.part.o $(OBJ_DIR)/game/guber/relativeZAngle.part.o $(OBJ_DIR)/game/guber/mpFPSCam_NetTargeting.part.o
$(OBJ_DIR)/game/guber/HeroBehavior.o: $(OBJ_DIR)/game/guber/doBehavior.part.o $(OBJ_DIR)/game/guber/doBehavior_Swing.part.o
$(OBJ_DIR)/game/guber/GameController.o: $(OBJ_DIR)/game/guber/updateGameController.part.o $(OBJ_DIR)/game/guber/gameControllerEndGame.part.o $(OBJ_DIR)/game/guber/getResurrectionSpot.part.o
$(OBJ_DIR)/game/guber/resetHero.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/guber/resetHero.part.o: code/game/guber/resetHero.c $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/guber/handleGadgetSwitching.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/guber/handleGadgetSwitching.part.o: code/game/guber/handleGadgetSwitching.c $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/guber/handleDamage.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/guber/handleDamage.part.o: code/game/guber/handleDamage.c $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/guber/relativeZAngle.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/guber/relativeZAngle.part.o: code/game/guber/relativeZAngle.c $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/guber/doBehavior.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/guber/doBehavior.part.o: code/game/guber/doBehavior.c $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/guber/doBehavior_Swing.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/guber/doBehavior_Swing.part.o: code/game/guber/doBehavior_Swing.c $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/guber/updateGameController.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/guber/updateGameController.part.o: code/game/guber/updateGameController.c $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/guber/gameControllerEndGame.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/guber/gameControllerEndGame.part.o: code/game/guber/gameControllerEndGame.c $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/guber/getResurrectionSpot.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/guber/getResurrectionSpot.part.o: code/game/guber/getResurrectionSpot.c $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/guber/mpFPSCam_NetTargeting.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/guber/mpFPSCam_NetTargeting.part.o: code/game/guber/mpFPSCam_NetTargeting.c $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)

# The vector spring uses the C compiler and only vf0 through vf5.
$(OBJ_DIR)/game/camera.o: $(OBJ_DIR)/game/cameraSpring.part.o
$(OBJ_DIR)/game/cameraSpring.part.o: code/game/cameraSpring.c code/include/game_vu0.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)

# Separate C register profiles for the electric particles and frozen-surface draw.
$(OBJ_DIR)/game/FXSpawn.o: $(OBJ_DIR)/game/FXSpawnElectric.part.o $(OBJ_DIR)/game/FXSpawnFrozen.part.o
$(OBJ_DIR)/game/FXSpawnElectric.part.o: code/game/FXSpawnElectric.c code/include/game_vu0.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/FXSpawnFrozen.part.o: code/game/FXSpawnFrozen.c code/include/game_vu0.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)

$(OBJ_DIR)/game/move.o: $(OBJ_DIR)/game/moveAnim.part.o
$(OBJ_DIR)/game/moveAnim.part.o: code/game/moveAnim.c $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)

# Compile UV projection and screen strips separately for their vf9 and -fno-gcse profiles.
$(OBJ_DIR)/game/draw2d.o: $(OBJ_DIR)/game/draw2dMap.part.o $(OBJ_DIR)/game/draw2dUvs.part.o
$(OBJ_DIR)/game/draw2dUvs.part.o: code/game/draw2dUvs.c code/include/game_vu0.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/draw2dMap.part.o: code/game/draw2dMap.c $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)

$(OBJ_DIR)/game/partupd.o: $(PARTUPD_OBJS)
$(PARTUPD_OBJS): $(OBJ_DIR)/game/partupd%.part.o: code/game/partupd%.c code/game/partupdVector.h code/include/game_vu0.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)

$(OBJ_DIR)/game/transitionmulti.o: $(OBJ_DIR)/game/transitionDraw.part.o $(OBJ_DIR)/game/transitionRules.part.o $(OBJ_DIR)/game/transitionIcons.part.o
$(OBJ_DIR)/game/transitionDraw.part.o: code/game/transitionDraw.c code/include/game_vu0.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/transitionRules.part.o: code/game/transitionRules.c code/include/game_vu0.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/transitionIcons.part.o: code/game/transitionIcons.c code/include/game_vu0.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)

$(OBJ_DIR)/game/help.o: $(OBJ_DIR)/game/helpUpdate.part.o
$(OBJ_DIR)/game/helpUpdate.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/helpUpdate.part.o: code/game/helpUpdate.c $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)

$(OBJ_DIR)/game/bmain.o: $(OBJ_DIR)/game/bmainUpdate.part.o
$(OBJ_DIR)/game/bmainUpdate.part.o: code/game/bmainUpdate.c $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)

$(OBJ_DIR)/game/weapons.o: $(WEAPONS_OBJS)
$(WEAPONS_OBJS): $(OBJ_DIR)/game/weapons%.part.o: code/game/weapons%.c code/game/weaponsVector.h code/game/fastfunc.h code/include/game_vu0.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)

$(OBJ_DIR)/game/initonce.o: $(OBJ_DIR)/game/initSystem.part.o
$(OBJ_DIR)/game/initSystem.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/initSystem.part.o: code/game/initSystem.c $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/loaders.o: $(OBJ_DIR)/game/attachPaintJobTextures.part.o $(OBJ_DIR)/game/setUpVisGif.part.o $(OBJ_DIR)/game/parsePermGsRam.part.o $(OBJ_DIR)/game/parseTfrag.part.o $(OBJ_DIR)/game/loadLevelData.part.o $(OBJ_DIR)/game/parseNpcChunk.part.o $(OBJ_DIR)/game/pushMobyStack.part.o
$(OBJ_DIR)/game/attachPaintJobTextures.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/attachPaintJobTextures.part.o: code/game/attachPaintJobTextures.c code/include/game_vu0.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/setUpVisGif.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/setUpVisGif.part.o: code/game/setUpVisGif.c code/include/game_vu0.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/parsePermGsRam.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/parsePermGsRam.part.o: code/game/parsePermGsRam.c $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/parseTfrag.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/parseTfrag.part.o: code/game/parseTfrag.c code/include/game_vu0.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/loadLevelData.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/loadLevelData.part.o: code/game/loadLevelData.c $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/parseNpcChunk.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/parseNpcChunk.part.o: code/game/parseNpcChunk.c $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/pushMobyStack.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/pushMobyStack.part.o: code/game/pushMobyStack.c code/include/game_vu0.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)

$(OBJ_DIR)/game/mobyutil.o: $(MOBYUTIL_OBJS)
$(MOBYUTIL_OBJS): $(OBJ_DIR)/game/mobyutil%.part.o: code/game/mobyutil%.c code/game/mobyutilVector.h code/include/game_vu0.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)

$(OBJ_DIR)/game/moveMoveSystemInit.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/move.o: $(MOVE_OBJS)
$(MOVE_OBJS): $(OBJ_DIR)/game/move%.part.o: code/game/move%.c code/game/moveVector.h code/include/game_vu0.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)

$(OBJ_DIR)/game/move.o: $(MOTION_OBJS)
$(MOTION_OBJS): $(OBJ_DIR)/game/motion%.part.o: code/game/motion%.c code/game/motionVector.h code/include/game_vu0.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)

$(OBJ_DIR)/game/quad.o: $(filter $(OBJ_DIR)/game/quad%.part.o,$(EFFECTS_PART_OBJS))
$(OBJ_DIR)/game/transition.o: $(filter $(OBJ_DIR)/game/transition%.part.o,$(EFFECTS_PART_OBJS))
$(OBJ_DIR)/game/FXUtil.o: $(filter $(OBJ_DIR)/game/FXUtil%.part.o,$(EFFECTS_PART_OBJS))
$(EFFECTS_PART_OBJS): $(OBJ_DIR)/game/%.part.o: code/game/%.c code/game/effectsCommonVector.h code/include/game_vu0.h code/game/fastfunc.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)

$(OBJ_DIR)/game/update/camera0.o: $(filter $(OBJ_DIR)/game/update/camera0%.part.o,$(UPDATE_PART_OBJS))
$(OBJ_DIR)/game/update/moby4249.o: $(filter $(OBJ_DIR)/game/update/moby4249%.part.o,$(UPDATE_PART_OBJS))
$(OBJ_DIR)/game/update/moby4265.o: $(filter $(OBJ_DIR)/game/update/moby4265%.part.o,$(UPDATE_PART_OBJS))
$(OBJ_DIR)/game/update/moby6295.o: $(filter $(OBJ_DIR)/game/update/moby6295%.part.o,$(UPDATE_PART_OBJS))
$(OBJ_DIR)/game/update/moby7326.o: $(filter $(OBJ_DIR)/game/update/moby7326%.part.o,$(UPDATE_PART_OBJS))
$(OBJ_DIR)/game/update/moby8374.o: $(filter $(OBJ_DIR)/game/update/moby8374%.part.o,$(UPDATE_PART_OBJS))
$(OBJ_DIR)/game/update/moby9747.o: $(filter $(OBJ_DIR)/game/update/moby9747%.part.o,$(UPDATE_PART_OBJS))
$(UPDATE_PART_OBJS): $(OBJ_DIR)/game/update/%.part.o: code/game/update/%.c code/game/update/updateVector.h code/include/game_vu0.h code/game/fastfunc.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)

# Link the C camera pass into the original draw object.
$(OBJ_DIR)/game/draw.o: $(OBJ_DIR)/game/buildOcclVisibility.part.o $(OBJ_DIR)/game/initViewContext.part.o $(OBJ_DIR)/game/calcWorldSpaceUV.part.o $(OBJ_DIR)/game/drawSprite.part.o $(OBJ_DIR)/game/fastDrawStripInit.part.o
$(OBJ_DIR)/game/buildOcclVisibility.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/buildOcclVisibility.part.o: code/game/buildOcclVisibility.c $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/initViewContext.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/initViewContext.part.o: code/game/initViewContext.c code/include/game_vu0.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/calcWorldSpaceUV.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/calcWorldSpaceUV.part.o: code/game/calcWorldSpaceUV.c $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/drawSprite.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/drawSprite.part.o: code/game/drawSprite.c code/include/stack_args.h code/include/stack_args_front.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/fastDrawStripInit.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/fastDrawStripInit.part.o: code/game/fastDrawStripInit.c $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)

$(OBJ_DIR)/game/draw.o: $(OBJ_DIR)/game/drawCamera.part.o
$(OBJ_DIR)/game/drawCamera.part.o: code/game/drawCamera.c code/include/game_vu0.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)

# Each chunk pass has its own VU register budget. Link the parts into the retail chunk object.
$(OBJ_DIR)/game/chunk.o: $(OBJ_DIR)/game/chunkSpawn.part.o $(OBJ_DIR)/game/chunkInit.part.o $(OBJ_DIR)/game/chunkBlock.part.o $(OBJ_DIR)/game/chunkSphere.part.o $(OBJ_DIR)/game/chunkCollision.part.o $(OBJ_DIR)/game/chunkPrune.part.o $(OBJ_DIR)/game/chunkRot.part.o
$(OBJ_DIR)/game/chunkSpawn.part.o: code/game/chunkSpawn.c code/game/chunkVu.h code/game/chunkState.h code/include/stack_args.h code/include/stack_args_front.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/chunkInit.part.o: code/game/chunkInit.c code/game/chunkVu.h code/game/chunkState.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/chunkBlock.part.o: code/game/chunkBlock.c code/game/chunkVu.h code/game/chunkState.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/chunkSphere.part.o: code/game/chunkSphere.c code/game/chunkVu.h code/game/chunkState.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/chunkCollision.part.o: code/game/chunkCollision.c code/game/chunkVu.h code/game/chunkState.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/chunkPrune.part.o: code/game/chunkPrune.c code/game/chunkVu.h code/game/chunkState.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/chunkRot.part.o: code/game/chunkRot.c $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)

$(OBJ_DIR)/game/navsysglobal.o: $(OBJ_DIR)/game/navSphere.part.o $(OBJ_DIR)/game/navInside.part.o $(OBJ_DIR)/game/navRoute.part.o $(OBJ_DIR)/game/navUpdate.part.o $(OBJ_DIR)/game/navClosest.part.o
$(OBJ_DIR)/game/navSphere.part.o: code/game/navSphere.c code/game/navVu.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/navInside.part.o: code/game/navInside.c code/game/navVu.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/navRoute.part.o: code/game/navRoute.c code/game/navVu.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/navUpdate.part.o: code/game/navUpdate.c code/game/navVu.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/navClosest.part.o: code/game/navClosest.c code/game/navVu.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)

$(OBJ_DIR)/game/navsyslocal.o: $(OBJ_DIR)/game/navCollect.part.o
$(OBJ_DIR)/game/navCollect.part.o: code/game/navCollect.c code/game/pathVu.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/navsyslocal.o: $(OBJ_DIR)/game/navSteer.part.o
$(OBJ_DIR)/game/navSteer.part.o: code/game/navSteer.c code/game/pathVu.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/path.o: $(OBJ_DIR)/game/path2D.part.o
$(OBJ_DIR)/game/path2D.part.o: code/game/path2D.c code/game/pathVu.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/path.o: $(OBJ_DIR)/game/path3D.part.o
$(OBJ_DIR)/game/path3D.part.o: code/game/path3D.c code/game/pathVu.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/freeze.o: $(OBJ_DIR)/game/freezeOrient.part.o
$(OBJ_DIR)/game/freezeOrient.part.o: code/game/freezeOrient.c code/game/pathVu.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/freeze.o: $(OBJ_DIR)/game/freezeUpdate.part.o
$(OBJ_DIR)/game/freezeUpdate.part.o: code/game/freezeUpdate.c code/game/pathVu.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)

$(OBJ_DIR)/game/hud.o: $(OBJ_DIR)/game/hudBank.part.o
$(OBJ_DIR)/game/hudBank.part.o: code/game/hudBank.c code/game/effectVu.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/hud.o: $(OBJ_DIR)/game/hudRotated.part.o
$(OBJ_DIR)/game/hudRotated.part.o: code/game/hudRotated.c code/game/effectVu.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/pad.o: $(OBJ_DIR)/game/padUpdate.part.o
$(OBJ_DIR)/game/padUpdate.part.o: code/game/padUpdate.c code/game/effectVu.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/shadow.o: $(OBJ_DIR)/game/shadowDraw.part.o
$(OBJ_DIR)/game/shadowDraw.part.o: code/game/shadowDraw.c code/game/effectVu.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/sound.o: $(OBJ_DIR)/game/soundPan.part.o
$(OBJ_DIR)/game/soundPan.part.o: code/game/soundPan.c code/game/effectVu.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/sound.o: $(OBJ_DIR)/game/soundUpdate.part.o
$(OBJ_DIR)/game/soundUpdate.part.o: code/game/soundUpdate.c code/game/effectVu.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/sound.o: $(OBJ_DIR)/game/soundPlay.part.o
$(OBJ_DIR)/game/soundPlay.part.o: code/game/soundPlay.c code/game/effectVu.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/sound.o: $(OBJ_DIR)/game/soundClass.part.o
$(OBJ_DIR)/game/soundClass.part.o: code/game/soundClass.c code/game/effectVu.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/water.o: $(OBJ_DIR)/game/waterHeight.part.o
$(OBJ_DIR)/game/waterHeight.part.o: code/game/waterHeight.c code/game/effectVu.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/mathutil.o: $(OBJ_DIR)/game/mathSlerp.part.o
$(OBJ_DIR)/game/mathSlerp.part.o: code/game/mathSlerp.c code/game/effectVu.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/mathutil.o: $(OBJ_DIR)/game/mathSphere.part.o
$(OBJ_DIR)/game/mathSphere.part.o: code/game/mathSphere.c code/game/effectVu.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)

$(OBJ_DIR)/game/projectgui/guisupport.o: $(OBJ_DIR)/game/projectgui/guiCursor.part.o
$(OBJ_DIR)/game/projectgui/guiCursor.part.o: code/game/projectgui/guiCursor.c code/game/projectgui/guiVu.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/projectgui/guisupport.o: $(OBJ_DIR)/game/projectgui/guiFrames.part.o
$(OBJ_DIR)/game/projectgui/guiFrames.part.o: code/game/projectgui/guiFrames.c code/game/projectgui/guiVu.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/projectgui/guisupport.o: $(OBJ_DIR)/game/projectgui/guiDialog.part.o
$(OBJ_DIR)/game/projectgui/guiDialog.part.o: code/game/projectgui/guiDialog.c code/game/projectgui/guiVu.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/projectgui/hud/hudradar.o: $(OBJ_DIR)/game/projectgui/hud/hudMap.part.o
$(OBJ_DIR)/game/projectgui/hud/hudMap.part.o: code/game/projectgui/hud/hudMap.c code/game/projectgui/guiVu.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/projectgui/hud/hudradar.o: $(OBJ_DIR)/game/projectgui/hud/hudCursor.part.o
$(OBJ_DIR)/game/projectgui/hud/hudCursor.part.o: code/game/projectgui/hud/hudCursor.c code/game/projectgui/guiVu.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/projectgui/hud/hudradar.o: $(OBJ_DIR)/game/projectgui/hud/hudView.part.o
$(OBJ_DIR)/game/projectgui/hud/hudView.part.o: code/game/projectgui/hud/hudView.c code/game/projectgui/guiVu.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/projectgui/hud/hudcomplete.o: $(OBJ_DIR)/game/projectgui/hud/hudRewards.part.o
$(OBJ_DIR)/game/projectgui/hud/hudRewards.part.o: code/game/projectgui/hud/hudRewards.c code/game/projectgui/guiVu.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/projectgui/hud/hudcomplete.o: $(OBJ_DIR)/game/projectgui/hud/hudBonus.part.o
$(OBJ_DIR)/game/projectgui/hud/hudBonus.part.o: code/game/projectgui/hud/hudBonus.c code/game/projectgui/guiVu.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/projectgui/menu/menuplanet.o: $(OBJ_DIR)/game/projectgui/menu/menuPlanets.part.o
$(OBJ_DIR)/game/projectgui/menu/menuPlanets.part.o: code/game/projectgui/menu/menuPlanets.c code/game/projectgui/guiVu.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/projectgui/menu/menuplanet.o: $(OBJ_DIR)/game/projectgui/menu/menuMods.part.o
$(OBJ_DIR)/game/projectgui/menu/menuMods.part.o: code/game/projectgui/menu/menuMods.c code/game/projectgui/guiVu.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/projectgui/pausemode/memcardcontrol.o: $(OBJ_DIR)/game/projectgui/pausemode/memcardButtons.part.o
$(OBJ_DIR)/game/projectgui/pausemode/memcardButtons.part.o: code/game/projectgui/pausemode/memcardButtons.c code/game/projectgui/guiVu.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/projectgui/menu/menuskinscreen.o: $(OBJ_DIR)/game/projectgui/menu/menuSkinModel.part.o
$(OBJ_DIR)/game/projectgui/menu/menuSkinModel.part.o: code/game/projectgui/menu/menuSkinModel.c code/game/projectgui/guiVu.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)

# Keep the C input handler in the original menu object.
$(OBJ_DIR)/game/projectgui/menu/menucheats.o: code/game/projectgui/menu/menucheats.h $(OBJ_DIR)/game/projectgui/menu/menucheatsInput.part.o
$(OBJ_DIR)/game/projectgui/menu/menucheatsInput.part.o: code/game/projectgui/menu/menucheatsInput.c code/game/projectgui/menu/menucheats.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)

$(OBJ_DIR)/game/projectgui/menu/menucontrols.o: code/game/projectgui/menu/menucontrols.h $(OBJ_DIR)/game/projectgui/menu/menucontrolsWidgets.part.o
$(OBJ_DIR)/game/projectgui/menu/menucontrolsWidgets.part.o: code/game/projectgui/menu/menucontrolsWidgets.c code/game/projectgui/menu/menucontrols.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)

# Only the two planet searches skip $9 for their loop stride.
$(OBJ_DIR)/game/projectgui/menu/menuplanet.o: code/game/projectgui/menu/menuplanet.h $(OBJ_DIR)/game/projectgui/menu/menuplanetSearch.part.o
$(OBJ_DIR)/game/projectgui/menu/menuplanetSearch.part.o: code/game/projectgui/menu/menuplanetSearch.cpp code/game/projectgui/menu/menuplanet.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)

$(OBJ_DIR)/game/projectgui/hud/hudmpnode.o: code/game/projectgui/hud/hudmpnode.h $(OBJ_DIR)/game/projectgui/hud/hudmpnodeSplit.part.o $(OBJ_DIR)/game/projectgui/hud/hudmpnodePulse.part.o
$(OBJ_DIR)/game/projectgui/hud/hudmpnodeSplit.part.o: code/game/projectgui/hud/hudmpnodeSplit.cpp code/game/projectgui/hud/hudmpnode.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)

$(OBJ_DIR)/game/projectgui/hud/hudmpnodePulse.part.o: code/game/projectgui/hud/hudmpnodePulse.cpp code/game/projectgui/hud/hudmpnode.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)

# The list-population loop needs GCSE off to preserve its spill placement.
$(OBJ_DIR)/game/projectgui/menu/menumission.o: code/game/projectgui/menu/menumission.h $(OBJ_DIR)/game/projectgui/menu/menumissionList.part.o
$(OBJ_DIR)/game/projectgui/menu/menumissionList.part.o: code/game/projectgui/menu/menumissionList.cpp code/game/projectgui/menu/menumission.h code/game/missionfunc.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)

# The nearest primitive search needs -fno-gcse. Other sticky updates need GCSE.
$(OBJ_DIR)/game/update/moby8244.o: $(OBJ_DIR)/game/update/moby8244Closest.part.o
$(OBJ_DIR)/game/update/moby8244Closest.part.o: code/game/update/moby8244Closest.cpp code/game/update/stickVars.h code/game/mobyutil.h code/include/game_vu0.h code/game/mathfunc_inline.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)

# Only the explosion particle loops require normal expensive optimizations.
$(OBJ_DIR)/game/update/moby5025.o: code/game/update/moby5025.h $(OBJ_DIR)/game/update/moby5025Explode.part.o
$(OBJ_DIR)/game/update/moby5025Explode.part.o: code/game/update/moby5025Explode.cpp code/game/update/moby5025.h code/game/partfunc.h code/game/mobyutil.h code/include/game_vu0.h code/game/mathfunc_inline.h code/game/FXSpawn.h code/game/FXUtil.h code/game/guber/RemoteHero.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)

# Only the electric particle loop needs -fno-sched-interblock.
$(OBJ_DIR)/game/update/moby4265.o: $(OBJ_DIR)/game/update/moby4265Elec.part.o
$(OBJ_DIR)/game/update/moby4265Elec.part.o: code/game/update/moby4265Elec.cpp code/game/partfunc.h code/game/mobyutil.h code/include/game_vu0.h code/game/mathfunc_inline.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)

# The boot and level 00 moby9923 ranges include the first moby8076 function.
# Compile it with its own SN flags and keep the shared object boundary intact.
$(OBJ_DIR)/game/update/moby9923.o: $(OBJ_DIR)/game/update/moby8076Damage.part.o
$(OBJ_DIR)/game/update/moby8076Damage.part.o: code/game/update/moby8076Damage.cpp code/game/update/sphereDamage.h code/game/update/collDamIn.h code/include/game_vu0.h code/game/mathfunc_inline.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)

$(GAME_SN_OBJS) $(GAME_SN_C_OBJS): $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
ifneq ($(strip $(LEVEL_SOURCES)),)
# Level sources take SAME_AS_BOOT functions from boot's compiled objects and SHARED ones
# from the shared sources' objects.
$(LEVEL_BUILD)/$(LEVEL)_link.ld: $(GAME_SN_OBJS) $(GAME_SN_C_OBJS) $(LEVEL_BUILD)/same.txt $(LEVEL_SHARED_OBJS)
endif
# A shared level source compiles once, for every image, and holds only its C: each image
# links its own split assembly for the functions still INCLUDE_ASM there.
ifneq ($(strip $(LEVEL_SHARED)),)
$(LEVEL_SHARED_OBJS): build/levels/shared/src/%.o: $(LEVEL_SHARED_DIR)/%.cpp $(GAME_SN_DEPS) code/include/level_source.h
	$(GAME_SN_COMPILE)
	cp $(@:.o=.cpp.o) $@
endif

$(OBJ_DIR)/%.o: code/%.cpp
	@$(MKDIR) -p $(dir $@)
	$(EEGXX) -c $(COMMON_COMPILE_FLAGS) $(INCLUDE) $< -o $@

# .vutext (VIF chains and VU microcode) is VU assembly written by split (tools/vu_split.py) and
# assembled by PS2SDK's dvp-as; the segment's wrapper includes the result.
DVP_BIN = $(PS2DEV_DIR)/dvp/bin
$(BUILD_DIR)/vu/vutext.bin: code/asm/build/vutext/vutext.vsm
	@$(MKDIR) -p $(dir $@)
	$(DVP_BIN)/dvp-as -o $(@:.bin=.o) $<
	$(DVP_BIN)/dvp-objcopy -O binary -j .vutext $(@:.bin=.o) $@
$(OBJ_DIR)/asm/build/vutext/000000.o: $(BUILD_DIR)/vu/vutext.bin

$(BUILD_DIR)/assets/%.o: assets/%.bin
	@$(MKDIR) -p $(dir $@)
	$(CROSS)-objcopy -I binary -O elf32-tradlittlemips -B mips $< $@

$(OBJ_DIR)/game/framebuf.o: $(OBJ_DIR)/game/bootPartSetMovieDrawSmallVIFChain.part.o
$(OBJ_DIR)/game/mobyanim_c.o: $(OBJ_DIR)/game/bootPartProcessManipulators.part.o
$(OBJ_DIR)/game/iopload.o: $(OBJ_DIR)/game/bootPartLoadIOPModuleQueue.part.o
$(OBJ_DIR)/game/framebuf.o: $(OBJ_DIR)/game/bootPartClearDrawBufferLarge.part.o
$(OBJ_DIR)/game/stats.o: $(OBJ_DIR)/game/bootPartSTCalculateExterminatorCardVisibility.part.o
$(OBJ_DIR)/game/skyfunc.o: $(OBJ_DIR)/game/bootPartSkyInitNightSprites.part.o
$(OBJ_DIR)/game/posteffects.o: $(OBJ_DIR)/game/bootPartPostEffectsCreateFrameBufferAlphaFromDepthimm.part.o
$(OBJ_DIR)/game/transitionfunc.o: $(OBJ_DIR)/game/bootPartTransitionPreSpace.part.o
$(OBJ_DIR)/game/mobyanim_c.o: $(OBJ_DIR)/game/bootPartNewPostUpdateMobyBsphere.part.o
$(OBJ_DIR)/game/vuchain.o: $(OBJ_DIR)/game/bootPartVU1setScissor.part.o
$(OBJ_DIR)/game/FXRegistry.o: $(OBJ_DIR)/game/bootPartSTScale.part.o
$(OBJ_DIR)/game/lights.o: $(OBJ_DIR)/game/bootPartCreatePointLight.part.o
$(OBJ_DIR)/game/stash.o: $(OBJ_DIR)/game/bootPartStashSendData.part.o
$(OBJ_DIR)/game/posteffects.o: $(OBJ_DIR)/game/bootPartPostEffectsAddStrips.part.o
$(OBJ_DIR)/game/mode.o: $(OBJ_DIR)/game/bootPartmodepop.part.o
$(OBJ_DIR)/game/transitionfunc.o: $(OBJ_DIR)/game/bootPartTransitionDrawSpace.part.o
$(OBJ_DIR)/game/update_core.o: $(OBJ_DIR)/game/bootPartmodemovieInit.part.o
$(OBJ_DIR)/game/fonts.o: $(OBJ_DIR)/game/bootPartFontSet.part.o
$(OBJ_DIR)/game/fonts.o: $(OBJ_DIR)/game/bootPartFontPrintdupe2.part.o
$(OBJ_DIR)/game/music.o: $(OBJ_DIR)/game/bootPartmusicTransition.part.o
$(OBJ_DIR)/game/menu.o: $(OBJ_DIR)/game/bootPartGuiDrawDecoratedWindow.part.o
$(OBJ_DIR)/game/effects.o: $(OBJ_DIR)/game/bootPartFXDrawCamFacingPoly.part.o
$(OBJ_DIR)/game/tfragfunc.o: $(OBJ_DIR)/game/bootPartDrawTfrag.part.o
$(BOOT_PART_C:code/%.c=$(OBJ_DIR)/%.part.o): $(OBJ_DIR)/game/%.part.o: code/game/%.c code/game/bootPartVector.h code/include/game_vu0.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
$(OBJ_DIR)/game/bootPartCreatePointLight.part.o: GAME_SN_AS_G = -G0

$(OBJ_DIR)/game/bootEntry.part.o: code/game/bootEntry.cpp code/game/boot.h $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
# Rebuild this unit on profile changes, including when switching back.
BOOT_OPTIONS ?= retail
.PHONY: FORCE_BOOT_OPTIONS
$(OBJ_DIR)/game/boot.o: FORCE_BOOT_OPTIONS
ifeq ($(BOOT_OPTIONS),retail)
$(OBJ_DIR)/game/boot.o: private GAME_COMPILE_FLAGS += -DBOOT_RETAIL_OPTIONS
$(OBJ_DIR)/game/boot.o: code/game/boot.cpp code/game/boot.h code/game/gameglobals.h $(OBJ_DIR)/game/bootEntry.part.o $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
else ifeq ($(BOOT_OPTIONS),safe)
$(OBJ_DIR)/game/boot.o: code/game/boot.cpp code/game/boot.h code/game/gameglobals.h $(OBJ_DIR)/game/bootEntry.part.o
	$(EEGXX) -c $(COMMON_COMPILE_FLAGS) $(INCLUDE) $< -o $(@:.o=.options.o)
	$(CROSS)-ld -EL -r --no-warn-mismatch $(@:.o=.options.o) $(filter %.part.o,$^) -o $@
else
$(error BOOT_OPTIONS must be retail or safe)
endif

$(OBJ_DIR)/game/guber/HeroTransitions.o: $(OBJ_DIR)/game/guber/heroStateTransitions.part.o
$(OBJ_DIR)/game/guber/heroStateTransitions.part.o: GAME_COMPILE_FLAGS := $(filter-out -mvu0-use-vf0-vf31,$(GAME_COMPILE_FLAGS))
$(OBJ_DIR)/game/guber/heroStateTransitions.part.o: code/game/guber/heroStateTransitions.c $(GAME_SN_DEPS)
	$(GAME_SN_RECIPE)
