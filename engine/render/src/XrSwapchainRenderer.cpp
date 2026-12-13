#if defined(__ANDROID__) && defined(VOXEN_WITH_VISION)
#include "voxen/vision/ImageRecognizer.hpp"
#endif
#include <voxen/render/XrSwapchainRenderer.hpp>
#include <voxen/render/OpenBrushStarsStroke.hpp>
#include <voxen/render/OpenBrushFireStroke.hpp>
#include <voxen/render/OpenBrushSunStroke.hpp>
#include <voxen/render/OpenBrushChaosCityStroke.hpp>
#include <voxen/render/OpenBrushSnowStroke.hpp>
#include <voxen/render/OpenBrushEmbersStroke.hpp>
#include <voxen/render/OpenBrushBubblesStroke.hpp>
#include <voxen/render/OpenBrushLightningStroke.hpp>
#include <voxen/render/OpenBrushNeonTrailsStroke.hpp>
#include <voxen/render/OpenBrushMagicDustStroke.hpp>
#include <voxen/render/OpenBrushChromaticWaveStroke.hpp>
#include <voxen/render/OpenBrushElectricityStroke.hpp>
#include <limits>
#include <map>
#include <fstream>
#include <voxen/render/MandelbulbMesh.hpp>
#include <voxen/render/OpenBrushDotsDraw.hpp>
#include <voxen/render/OpenBrushDotsBinary.hpp>
#include <voxen/render/OpenBrushTilt.hpp>
#include <voxen/render/OpenBrushTiltCache.hpp>
#ifdef VOXEN_WITH_GLB_IMPORT
#include <voxen/render/PanoramaImage.hpp>
#endif
#ifdef VOXEN_WITH_GLB_IMPORT
#include <voxen/scene/GlbMeshDecoder.hpp>
#include <voxen/render/GlbParticleEffect.hpp>
#endif
#ifdef VOXEN_WITH_IMGUI
#include <imgui.h>
#include <backends/imgui_impl_vulkan.h>
#include <voxen/ui/CarouselUi.hpp>
#include <voxen/ui/SpatialPanelInput.hpp>
#endif

#ifdef _WIN32
#include <windows.h>
#include <unknwn.h>
#endif
#include <openxr/openxr_platform.h>

#ifdef __ANDROID__
#include <android/log.h>
#else
#include <cstdio>
#endif

#include "torusKnotVert.spv.hpp"
#include "spikeBloomVert.spv.hpp"
#include "jellyfishVert.spv.hpp"
#include "tentacleCreatureVert.spv.hpp"
#include "tentacleCreatureFrag.spv.hpp"
#include "earthwormVert.spv.hpp"
#include "metaballsVert.spv.hpp"
#include "cloudVert.spv.hpp"
#include "cloudFrag.spv.hpp"
#include "organicSphereVert.spv.hpp"
#include "organicSphereFrag.spv.hpp"
#include "cubeVert.spv.hpp"
#include "voxenPlasmaFrag.spv.hpp"
#include "voxenSpheresFrag.spv.hpp"
#include "voxenMandelbulbFrag.spv.hpp"
#include "voxenFractalPyramidFrag.spv.hpp"
#include "voxenPhyllotaxisFrag.spv.hpp"
#include "voxenStickmanEchoFrag.spv.hpp"
#include "voxenCacodemonFrag.spv.hpp"
#include "voxenGoldeenFrag.spv.hpp"
#include "voxenPbrSmileFrag.spv.hpp"
#include "voxenCubeCloudFrag.spv.hpp"
#include "voxenRubikCubeFrag.spv.hpp"
#include "voxenFlatCubeVert.spv.hpp"
#include "voxenVolumeVert.spv.hpp"
#include "voxenAttractorVert.spv.hpp"
#include "voxenAttractorFrag.spv.hpp"
#include "fractalVert.spv.hpp"
#include "laserFrag.spv.hpp"
#include "handOutlineFrag.spv.hpp"
#include "liquidRoomFrag.spv.hpp"
#include "solidWallFrag.spv.hpp"
#include "mandelbulbLitVert.spv.hpp"
#include "mandelbulbLitFrag.spv.hpp"
#include "openbrushMeshVert.spv.hpp"
#include "openbrushMeshFrag.spv.hpp"
#include "openbrushBubblesVert.spv.hpp"
#include "openbrushBubblesFrag.spv.hpp"
#include "openbrushEmbersVert.spv.hpp"
#include "openbrushEmbersFrag.spv.hpp"
#include "openbrushSnowVert.spv.hpp"
#include "openbrushSnowFrag.spv.hpp"
#include "openbrushFireVert.spv.hpp"
#include "openbrushFireFrag.spv.hpp"
#include "openbrushSunVert.spv.hpp"
#include "openbrushSunFrag.spv.hpp"
#include "openbrushChaosCityVert.spv.hpp"
#include "openbrushChaosCityFrag.spv.hpp"
#include "openbrushLightningVert.spv.hpp"
#include "openbrushLightningFrag.spv.hpp"
#include "openbrushNeonTrailsVert.spv.hpp"
#include "openbrushNeonTrailsFrag.spv.hpp"
#include "openbrushMagicDustVert.spv.hpp"
#include "openbrushMagicDustFrag.spv.hpp"
#include "openbrushChromaticWaveVert.spv.hpp"
#include "openbrushChromaticWaveFrag.spv.hpp"
#include "openbrushElectricityVert.spv.hpp"
#include "openbrushElectricityFrag.spv.hpp"
#include "openbrushSmokeVert.spv.hpp"
#include "openbrushSmokeFrag.spv.hpp"
#include "openbrushDotsVert.spv.hpp"
#include "openbrushDotsFrag.spv.hpp"
#include "glbOriginalVert.spv.hpp"
#include "glbOriginalFrag.spv.hpp"
#include "glbTexturedVert.spv.hpp"
#include "glbTexturedFrag.spv.hpp"
#include "meshWireVert.spv.hpp"
#include "meshWireFrag.spv.hpp"
#include "meshDepthVert.spv.hpp"
#include "meshDepthFrag.spv.hpp"
#include "matrixRainFrag.spv.hpp"
#include "chromaticEdgesFrag.spv.hpp"
#include "cosmicPaletteFrag.spv.hpp"
#include "synthwaveSunsetFrag.spv.hpp"
#include "oceanWavesFrag.spv.hpp"
#include "universeWithinFrag.spv.hpp"
#include "cyberCityFrag.spv.hpp"
#include "voronoiFallFrag.spv.hpp"
#include "tanGlitchFrag.spv.hpp"
#include "heppGlowFrag.spv.hpp"
#include "phiFieldFrag.spv.hpp"
#include "soundDemoFrag.spv.hpp"
#include "midnightRideFrag.spv.hpp"
#include "rainbowSpiralFrag.spv.hpp"
#include "mobiusSpiralFrag.spv.hpp"
#include "thereminWaveFrag.spv.hpp"
#include "geometricKaleidoscopeFrag.spv.hpp"
#include "mandelbrotZoomFrag.spv.hpp"
#include "carouselFrag.spv.hpp"
#include "galleryPortalFrag.spv.hpp"
#include "galleryCylinderVert.spv.hpp"
#include "galleryCylinderFrag.spv.hpp"
#include "galleryCylinderPictureFrag.spv.hpp"
#include "surfacePictureFrag.spv.hpp"
#include "surfacePreviewFrag.spv.hpp"
#include <voxen/scene/PortalCylinderInteraction.hpp>
#include <voxen/scene/PortalProximityAudio.hpp>
#include "mechanicalCannonFrag.spv.hpp"
#include "imguiPanelFrag.spv.hpp"
#include "panoramaVert.spv.hpp"
#include "panoramaFrag.spv.hpp"

#include <algorithm>
#include <future>
#include <cmath>
#include <array>
#include <cstring>
#include <cfloat>
#include <cctype>
#include <stdexcept>
#include <string>
#include <vector>

namespace voxen::render {
namespace {

void checkXr(XrResult result, const char* operation) {
    if (XR_FAILED(result)) {
        throw std::runtime_error(std::string(operation) + " failed with XrResult " + std::to_string(result));
    }
}

void checkVk(VkResult result, const char* operation) {
    if (result != VK_SUCCESS) {
        throw std::runtime_error(std::string(operation) + " failed with VkResult " + std::to_string(result));
    }
}

#ifdef __ANDROID__
std::vector<std::string> scanVideoFiles() {
    const std::filesystem::path folder =
        "/sdcard/Android/data/org.voxen.xr/files/Videos";
    std::vector<std::string> files;
    try {
        std::filesystem::create_directories(folder);
        for (const auto& entry : std::filesystem::directory_iterator(folder)) {
            if (!entry.is_regular_file() || entry.is_symlink()) continue;
            std::string ext=entry.path().extension().string();
            std::transform(ext.begin(),ext.end(),ext.begin(),[](unsigned char c) {
                return static_cast<char>(std::tolower(c));
            });
            if (ext == ".mp4") files.push_back(entry.path().filename().string());
        }
        std::sort(files.begin(),files.end());
    } catch (const std::filesystem::filesystem_error&) {
        files.clear();
    }
    return files;
}
#endif

} // namespace

voxen::scene::EnvironmentSurface freeMediaPlane(
    const voxen::gallery::SavedFreeMedia& media) {
    voxen::scene::EnvironmentSurface surface{};
    surface.tracked=true;
    surface.persistentUuid="f";
    surface.classification=voxen::scene::SurfaceClass::Wall;
    surface.center=media.center;
    surface.orientation=media.orientation;
    surface.halfExtents=media.halfExtents;
    return surface;
}

#ifdef VOXEN_WITH_GLB_IMPORT
void XrSwapchainRenderer::rescanGlbAssets() {
    glbAssetPaths_.clear();
    glbAssetNames_.clear();
    try {
        std::filesystem::create_directories(glbAssetRoot_);
        for(const auto& item:std::filesystem::directory_iterator(glbAssetRoot_)) {
            if(!item.is_regular_file() || item.is_symlink())continue;
            auto extension=item.path().extension().string();
            std::transform(extension.begin(),extension.end(),extension.begin(),
                           [](unsigned char v){return static_cast<char>(std::tolower(v));});
            if(extension!=".glb")continue;
            glbAssetPaths_.push_back(item.path());
        }
        std::sort(glbAssetPaths_.begin(),glbAssetPaths_.end());
        for(const auto& path:glbAssetPaths_)
            glbAssetNames_.push_back(path.filename().string());
    } catch(const std::exception&) {
        glbAssetPaths_.clear();
        glbAssetNames_.clear();
    }
}
#endif

std::filesystem::path XrSwapchainRenderer::selectedBackgroundVideo() const {
#if defined(__ANDROID__) && defined(VOXEN_WITH_IMGUI)
    const int i=imguiCarousel_.videoSelected;
    if(imguiCarousel_.backgroundSourceKind==2 &&
       imguiCarousel_.backgroundTargetSurface==-1 && i>=0 &&
       static_cast<std::size_t>(i)<imguiCarousel_.videoFiles.size())
        return std::filesystem::path("/sdcard/Android/data/org.voxen.xr/files/Videos") /
            imguiCarousel_.videoFiles[static_cast<std::size_t>(i)];
#endif
    return {};
}

std::optional<XrSwapchainRenderer::SurfaceVideoSelection>
XrSwapchainRenderer::selectedSurfaceVideo() const {
#if defined(__ANDROID__) && defined(VOXEN_WITH_IMGUI)
    // The decoder is single-stream. While snapped, use the provisional video;
    // releasing outside restores the previous selection automatically.
    const auto& drag=imguiCarousel_.mediaDrag;
    if(drag.active && drag.snapped && drag.media.kind==2 && !drag.media.filename.empty())
        for(const auto& surface:environmentSurfaces_.surfaces())
            if(surface.tracked && surface.persistentUuid==drag.snapped->uuid)
                return SurfaceVideoSelection{
                    std::filesystem::path("/sdcard/Android/data/org.voxen.xr/files/Videos") /
                        std::filesystem::path(drag.media.filename).filename(),surface};
    // One Android decoder: preview takes precedence, then a placed free quad,
    // then a surface assignment. All share the same surface-video pipeline.
    if(imguiCarousel_.mediaPlacementEnabled && imguiCarousel_.mediaToolKind==2 &&
       !imguiCarousel_.mediaToolFilename.empty() && controllerTracked_[1]) {
        const auto& pose=controllerPoses_[1];
        const auto& q=pose.orientation;
        const float d=imguiCarousel_.mediaDrag.visibleDistance;
        voxen::gallery::SavedFreeMedia preview;
        preview.kind=2;
        preview.center={pose.position.x-d*2.f*(q.x*q.z+q.w*q.y),
            pose.position.y-d*2.f*(q.y*q.z-q.w*q.x),
            pose.position.z-d*(1.f-2.f*(q.x*q.x+q.y*q.y))};
        preview.orientation={q.x,q.y,q.z,q.w};
        const float size=.14f*imguiCarousel_.mediaPreviewScale;
        preview.halfExtents={size,size};
        for(const auto& surface:environmentSurfaces_.surfaces())
            if(imguiCarousel_.mediaPreviewSurface>=0 &&
               surface.id==static_cast<std::uint64_t>(imguiCarousel_.mediaPreviewSurface))
                return SurfaceVideoSelection{
                    std::filesystem::path("/sdcard/Android/data/org.voxen.xr/files/Videos") /
                    imguiCarousel_.mediaToolFilename,surface};
        return SurfaceVideoSelection{
            std::filesystem::path("/sdcard/Android/data/org.voxen.xr/files/Videos") /
            imguiCarousel_.mediaToolFilename,freeMediaPlane(preview)};
    }
    for(const auto& media:freeMedia_)if(media.kind==2 && !media.filename.empty())
        return SurfaceVideoSelection{
            std::filesystem::path("/sdcard/Android/data/org.voxen.xr/files/Videos") /
                media.filename,freeMediaPlane(media)};
    for(const auto& surface : environmentSurfaces_.surfaces()) {
        if(!surface.tracked || surface.halfExtents[0]<=0.05f ||
            surface.halfExtents[1]<=0.05f) continue;
        if(drag.active && drag.snapped && surface.persistentUuid==drag.snapped->uuid &&
           drag.media.kind!=2)continue;
        const auto* media=imguiCarousel_.mediaEditor.find(surface.persistentUuid);
        if(drag.active && drag.snapped && surface.persistentUuid==drag.snapped->uuid)
            media=&drag.media;
        if(!media || media->kind!=2 || media->filename.empty())continue;
        const auto path=std::filesystem::path("/sdcard/Android/data/org.voxen.xr/files/Videos") /
            std::filesystem::path(media->filename).filename();
        return SurfaceVideoSelection{path,surface};
    }
#endif
    return std::nullopt;
}

std::filesystem::path XrSwapchainRenderer::selectedWallVideo() const {
#if defined(__ANDROID__) && defined(VOXEN_WITH_IMGUI)
    const int i=imguiCarousel_.wallVideoSelected;
    if(imguiCarousel_.wallSourceKind==2 && i>=0 &&
       static_cast<std::size_t>(i)<imguiCarousel_.videoFiles.size())
        return std::filesystem::path("/sdcard/Android/data/org.voxen.xr/files/Videos") /
            imguiCarousel_.videoFiles[static_cast<std::size_t>(i)];
#endif
    return {};
}

void XrSwapchainRenderer::rescanPanoramaAssets() {
#ifdef VOXEN_WITH_IMGUI
    const int oldIndex=imguiCarousel_.panoramaSelected;
    const std::string oldName=(oldIndex>=0 && static_cast<std::size_t>(oldIndex)<panoramaNames_.size())
        ? panoramaNames_[oldIndex] : std::string{};
#endif
    panoramaNames_.clear();
    try {
        if(panoramaRoot_.empty())return;
        std::filesystem::create_directories(panoramaRoot_);
        for(const auto& item:std::filesystem::directory_iterator(panoramaRoot_)) {
            if(!item.is_regular_file() || item.is_symlink())continue;
            auto ext=item.path().extension().string();
            std::transform(ext.begin(),ext.end(),ext.begin(),
                [](unsigned char c){return static_cast<char>(std::tolower(c));});
            if(ext==".jpg" || ext==".jpeg" || ext==".png")
                panoramaNames_.push_back(item.path().filename().string());
        }
        std::sort(panoramaNames_.begin(),panoramaNames_.end());
#ifdef VOXEN_WITH_IMGUI
        const auto found=std::find(panoramaNames_.begin(),panoramaNames_.end(),oldName);
        imguiCarousel_.panoramaSelected=oldName.empty() || found==panoramaNames_.end()
            ? -1 : static_cast<int>(found-panoramaNames_.begin());
        // Preserve the loaded texture when a rescan leaves the selection unchanged.
        if(imguiCarousel_.panoramaSelected!=oldIndex)
            panoramaDecodedSelection_=-2;
#endif
    } catch(const std::exception&) {
        panoramaNames_.clear();
    }
}

void XrSwapchainRenderer::configureSceneStorage(const std::filesystem::path& root) {
    sceneRepository_ = std::make_unique<voxen::gallery::SceneRepository>(root);
#ifdef __ANDROID__
    panoramaRoot_="/sdcard/Android/data/org.voxen.xr/files/Backgrounds";
#else
    panoramaRoot_=root / "Backgrounds";
#endif
    rescanPanoramaAssets();
#if defined(__ANDROID__) && defined(VOXEN_WITH_IMGUI)
    imguiCarousel_.videoFiles=scanVideoFiles();
#endif
    portalManager_ = std::make_unique<voxen::gallery::PortalManager>(*sceneRepository_);
    // Retire the old built-in demo from existing installations too.
    // It must not reappear after a repository refresh or application restart.
    if(sceneRepository_->loadSceneMetadata(mechanicalCannonSceneId_))
        sceneRepository_->deleteScene(mechanicalCannonSceneId_);
    refreshSceneIndex();
    selectedSceneIndex_ = 0;
#ifdef VOXEN_WITH_GLB_IMPORT
    // Debug-only static asset; requires explicit file in app-private storage.
#ifdef __ANDROID__
    glbAssetRoot_="/sdcard/Android/data/org.voxen.xr/files/assets";
#else
    glbAssetRoot_=root / "assets";
#endif
    rescanGlbAssets();
    refreshSceneIndex();
#endif
}

void XrSwapchainRenderer::refreshSceneIndex() {
    sceneIds_=sceneRepository_?sceneRepository_->listScenes():
        std::vector<voxen::gallery::SceneId>{};
#ifdef VOXEN_WITH_GLB_IMPORT
    // Explicit scenes/ directory: never promote small object GLBs.
    // Persist a lightweight scene record so PortalManager can place it.
    const auto scenesDir=glbAssetRoot_/"scenes";
    if(!glbAssetRoot_.empty()) {
        std::error_code ec;
        std::filesystem::create_directories(scenesDir,ec);
        for(std::filesystem::directory_iterator it(scenesDir,ec),end;!ec && it!=end;it.increment(ec)) {
            if(!it->is_regular_file(ec) || it->is_symlink(ec))continue;
            auto ext=it->path().extension().string();
            std::transform(ext.begin(),ext.end(),ext.begin(),
                [](unsigned char c){return static_cast<char>(std::tolower(c));});
            if(ext!=".glb")continue;
            if(std::filesystem::exists(it->path().string()+".voxen-deleted"))continue;
            const auto filename=it->path().filename().string();
            // Deterministic ID, independent of directory iteration order.
            std::uint64_t hash=14695981039346656037ull;
            for(unsigned char c:filename){hash^=c;hash*=1099511628211ull;}
            const auto id=std::string("glb-")+std::to_string(hash);
            if(!sceneRepository_->loadSceneMetadata(id)) {
                voxen::gallery::SceneRecord record;
                record.id=id;
                record.displayName=it->path().stem().string()+" [GLB]";
                record.preview.boundingRadiusMeters=2.5f;
                record.preview.materialPreset=4;
                record.payloadAsset="scene.bin";
                sceneRepository_->saveScene(record,"GLB_SCENE_V1\n"+filename);
            }
        }
        sceneIds_=sceneRepository_->listScenes();
    }
#endif
    // .tilt files are scene assets, never standalone Voxen or eager GPU loads.
#ifdef __ANDROID__
    const std::filesystem::path tiltDir="/sdcard/Android/data/org.voxen.xr/files/tilts";
#else
    const std::filesystem::path tiltDir="tilts";
#endif
    if(sceneRepository_) {
        std::error_code ec;
        std::filesystem::create_directories(tiltDir,ec);
        for(std::filesystem::directory_iterator it(tiltDir,ec),end;
            !ec && it!=end;it.increment(ec)) {
            if(!it->is_regular_file(ec) || it->is_symlink(ec) ||
               (it->path().extension()!=".tilt" && it->path().extension()!=".vxmesh"))continue;
            if(std::filesystem::exists(it->path().string()+".voxen-deleted"))continue;
            const auto filename=it->path().filename().string();
            std::uint64_t hash=14695981039346656037ull;
            for(unsigned char c:filename){hash^=c;hash*=1099511628211ull;}
            const auto id=std::string("tilt-")+std::to_string(hash);
            if(!sceneRepository_->loadSceneMetadata(id)) {
                voxen::gallery::SceneRecord record;
                record.id=id;
                record.displayName=it->path().stem().string()+
                    (it->path().extension()==".vxmesh"?" [Open Brush compiled]":" [Open Brush]");
                record.preview.boundingRadiusMeters=2.5f;
                record.preview.materialPreset=4;
                record.payloadAsset="scene.bin";
                sceneRepository_->saveScene(record,"TILT_SCENE_V1\\n"+filename);
            }
        }
        sceneIds_=sceneRepository_->listScenes();
    }
    sceneLabels_.clear();
    scenePreviewCache_.clear();
    sceneLabels_.reserve(sceneIds_.size());
    for(const auto& id:sceneIds_) {
        const auto metadata=sceneRepository_->loadSceneMetadata(id);
        if(metadata) {
            scenePreviewCache_[id]=metadata->preview;
            sceneLabels_.push_back(metadata->displayName+
                "  [proxy " + std::to_string(metadata->preview.boundingRadiusMeters).substr(0,4) + "m]");
        } else {
            sceneLabels_.push_back(id);
        }
    }
}

void XrSwapchainRenderer::setLocalizedGalleryRoom(
    std::optional<voxen::gallery::LocalizedRoom> room) {
    if(portalManager_) portalManager_->setLocalization(std::move(room));
}

std::vector<voxen::gallery::VisiblePortal> XrSwapchainRenderer::visibleGalleryPortals() const {
    return portalManager_ ? portalManager_->visible()
                          : std::vector<voxen::gallery::VisiblePortal>{};
}

std::optional<voxen::gallery::FloorHit> XrSwapchainRenderer::galleryFloorHit() const {
    if(!controllerTracked_[1])return std::nullopt;
    const auto& pose=controllerPoses_[1];
    const auto& q=pose.orientation;
    const std::array<float,3> direction{
        -2.f*(q.x*q.z+q.w*q.y),
        -2.f*(q.y*q.z-q.w*q.x),
        -(1.f-2.f*(q.x*q.x+q.y*q.y))};
    return voxen::gallery::intersectTrackedFloor(
        environmentSurfaces_.surfaces(),
        {pose.position.x,pose.position.y,pose.position.z},direction);
}

bool XrSwapchainRenderer::placeGalleryPortalFromRightController() {
    if(!portalManager_ || !portalManager_->localized() ||
       selectedSceneIndex_<0 ||
       static_cast<std::size_t>(selectedSceneIndex_)>=sceneIds_.size())return false;
    const auto hit=galleryFloorHit();
    if(!hit)return false;
    const auto id=portalManager_->place(sceneIds_[selectedSceneIndex_],*hit);
    if(id)selectedPortalId_=*id;
    return id.has_value();
}

bool XrSwapchainRenderer::selectGalleryPortalFromRightController() {
    if(!portalManager_ || !portalManager_->localized())return false;
    const auto hit=galleryFloorHit();
    if(!hit)return false;
    selectedPortalId_=portalManager_->nearest(*hit);
    return selectedPortalId_.has_value();
}

bool XrSwapchainRenderer::moveSelectedGalleryPortalFromRightController() {
    if(!portalManager_ || !selectedPortalId_)return false;
    const auto hit=galleryFloorHit();
    return hit && portalManager_->move(*selectedPortalId_,*hit);
}

bool XrSwapchainRenderer::deleteSelectedGalleryPortal() {
    if(!portalManager_ || !selectedPortalId_)return false;
    if(!portalManager_->erase(*selectedPortalId_))return false;
    selectedPortalId_.reset();
    return true;
}

std::vector<voxen::gallery::SceneId> XrSwapchainRenderer::savedSceneIds() const {
    return sceneRepository_ ? sceneRepository_->listScenes()
                            : std::vector<voxen::gallery::SceneId>{};
}

void XrSwapchainRenderer::requestGalleryDelete() {
#ifdef VOXEN_WITH_IMGUI
    if(editingMode() && !immersiveSceneActive_ && controllerTracked_[1]) {
        // The B button is shared with gallery deletion. In edit mode it
        // ray-selects the nearest free quad or MR-media attachment.
        const auto& pose=controllerPoses_[1];
        const auto& q=pose.orientation;
        const std::array<float,3> origin{pose.position.x,pose.position.y,pose.position.z};
        const std::array<float,3> dir{
            -2.f*(q.x*q.z+q.w*q.y),-2.f*(q.y*q.z-q.w*q.x),
            -(1.f-2.f*(q.x*q.x+q.y*q.y))};
        float nearest=std::numeric_limits<float>::max();
        std::optional<std::size_t> freeIndex;
        std::string surfaceUuid;
        for(std::size_t i=0;i<freeMedia_.size();++i) {
            auto pickPlane=freeMediaPlane(freeMedia_[i]);
            // Small previews remain pickable without enlarging their render quad.
            pickPlane.halfExtents[0]=std::max(pickPlane.halfExtents[0],.065f);
            pickPlane.halfExtents[1]=std::max(pickPlane.halfExtents[1],.065f);
            const auto hit=voxen::ui::hitMediaSurface(pickPlane,origin,dir);
            if(hit && hit->depth<nearest) {
                nearest=hit->depth;
                freeIndex=i;
                surfaceUuid.clear();
            }
        }
        for(const auto& surface:environmentSurfaces_.surfaces()) {
            if(!imguiCarousel_.mediaEditor.find(surface.persistentUuid))continue;
            const auto hit=voxen::ui::hitMediaSurface(surface,origin,dir);
            if(hit && hit->depth<nearest) {
                nearest=hit->depth;
                freeIndex.reset();
                surfaceUuid=surface.persistentUuid;
            }
        }
        if(freeIndex) {
            freeMedia_.erase(freeMedia_.begin()+static_cast<std::ptrdiff_t>(*freeIndex));
            imguiCarousel_.selectedFreeMedia=-1;
            draggedFreeMedia_.reset();
            imguiCarousel_.applyMediaStatus="Free media deleted";
        } else if(!surfaceUuid.empty()) {
            imguiCarousel_.mediaEditor.assign(surfaceUuid,std::nullopt);
            imguiCarousel_.applyMediaStatus="Surface media removed; Sobel restored";
        }
        return;
    }
#endif
    // Delete only the current ray-hovered gallery sphere; never delete a
    // previous selection or an immersive-scene object by accident.
    if(editingMode() || immersiveSceneActive_ || galleryDragging_ ||
       pendingGalleryFloorAction_!=0 || !portalManager_ || !portalManager_->localized())
        return;
    if(!galleryHoveredId_) {
#ifdef __ANDROID__
        __android_log_print(ANDROID_LOG_INFO,"VoxenGallery","B delete: no hovered sphere");
#endif
        return;
    }
    const auto id=*galleryHoveredId_;
    const bool ok=portalManager_->erase(id);
#ifdef __ANDROID__
    __android_log_print(ok?ANDROID_LOG_INFO:ANDROID_LOG_WARN,"VoxenGallery",
                        "B delete hovered sphere: %s",ok?"success":"failed");
#endif
    if(ok) {
        selectedPortalId_.reset();
        galleryHoveredId_.reset();
        galleryDeleteArmedUntil_={};
#ifdef VOXEN_WITH_IMGUI
        imguiCarousel_.sceneStatus="Sphere deleted; saved scene retained";
#endif
    }
}

void XrSwapchainRenderer::setEditingMode(bool enabled) noexcept {
#ifdef VOXEN_WITH_IMGUI
    if(immersiveSceneActive_)return;
    if(enabled==imguiCarousel_.editMode) {
        imguiCarousel_.visible=enabled;
        return;
    }
    if(enabled) {
        galleryDragging_=false;
        selectedPortalId_.reset();
        galleryHoveredId_.reset();
        galleryDeleteArmedUntil_={};
        imguiCarousel_=editorSettings_;
        imguiCarousel_.editMode=true;
        imguiCarousel_.visible=true;
        imguiCarousel_.selectedFreeMedia=-1;
        voxens_.swap(editorVoxens_);
        freeMedia_.swap(editorFreeMedia_);
        draggedFreeMedia_.reset();
        smokePaintDirty_=true;
        pendingGalleryFloorAction_=0;
    } else {
        editorSettings_=imguiCarousel_;
        editorSettings_.editMode=true;
        editorSettings_.visible=true;
        voxens_.swap(editorVoxens_);
        freeMedia_.swap(editorFreeMedia_);
        smokePaintDirty_=true;
        imguiCarousel_.editMode=false;
        imguiCarousel_.visible=false;
        // Keep the panorama in editorSettings_ for the next edit session,
        // but Gallery must always render the live Sobel passthrough.
        imguiCarousel_.panoramaSelected=-1;
        imguiCarousel_.backgroundSourceKind=0;
        imguiCarousel_.backgroundTargetSurface=-1;
        imguiCarousel_.videoSelected=-1;
        imguiCarousel_.wallSourceKind=0;
        imguiCarousel_.wallVideoSelected=-1;
        imguiCarousel_.mediaEditor.restore({});
        panoramaFadeActive_=false;
        ambientMusic_.configure(0,false,0.f);
        mp3Library_.update(-1,false,0.f);
    }
    lastVoxenValid_=false;
    panelAimed_=false;
    galleryEntryCandidate_.reset();
    galleryEntryArmed_=true;
#else
    (void)enabled;
#endif
}

void XrSwapchainRenderer::updateGalleryWalkIn(const XrVector3f& headPosition) {
    galleryHeadPosition_=headPosition;
#if defined(__ANDROID__) && defined(VOXEN_WITH_VISION)
    const bool visionGallery=!editingMode() && !immersiveSceneActive_ && !galleryDragging_ && pendingGalleryFloorAction_==0;
    voxen::vision::galleryRecognitionEnabled.store(visionGallery);
    if(voxen::vision::sceneTwoRequested.exchange(false) && visionGallery && sceneRepository_) {
        bool loaded=false;
        for(const auto& id:sceneIds_) {
            const auto meta=sceneRepository_->loadSceneMetadata(id);
            if(meta && meta->displayName=="Scene 2") {
                loaded=enterImmersiveScene(id);
                break;
            }
        }
        __android_log_print(loaded?ANDROID_LOG_INFO:ANDROID_LOG_WARN,"VoxenVision","Scene 2 %s",loaded?"loaded":"not found or load failed");
        if(loaded) { voxen::vision::galleryRecognitionEnabled.store(false); return; }
    }
#endif
#ifdef VOXEN_WITH_GLB_IMPORT
    if(immersiveGlbDecoding_ &&
       immersiveGlbDecodeFuture_.wait_for(std::chrono::seconds(0))==std::future_status::ready) {
        immersiveGlbDecoding_=false;
        try {
            auto decoded=immersiveGlbDecodeFuture_.get();
            if(!immersiveSceneActive_)return;
            // Height belongs to the selected portal placement in room gallery metadata.
            float offsetY=0.f;
            if(portalManager_ && immersivePortalId_) {
                for(const auto& portal:portalManager_->visible())
                    if(portal.id==*immersivePortalId_) {
                        offsetY=portal.sceneHeightOffsetMeters;
                        break;
                    }
            }
#ifdef __ANDROID__
            __android_log_print(ANDROID_LOG_INFO,"VoxenGLB",
                "Scene vertical offset from gallery=%.3f m",offsetY);
#endif
            if(loadDemoGlb(immersiveGlbDecodePath_,std::move(decoded))) {
                glbPlacement_={headPosition.x,offsetY,headPosition.z};
                glbPlaced_=true;
#ifdef __ANDROID__
                __android_log_print(ANDROID_LOG_INFO,"VoxenGLB",
                    "Immersive GLB GPU ready, vertical offset %.3f m",offsetY);
#endif
            } else {
#ifdef __ANDROID__
                __android_log_print(ANDROID_LOG_ERROR,"VoxenGLB","Immersive GPU upload failed");
#endif
                leaveImmersiveScene();
            }
        } catch(const std::exception& e) {
#ifdef __ANDROID__
            __android_log_print(ANDROID_LOG_ERROR,"VoxenGLB","Async GLB decode failed: %s",e.what());
#endif
            leaveImmersiveScene();
        }
    }
#endif
    if(editingMode() || pendingGalleryFloorAction_!=0 || galleryDragging_)return;
    if(!portalManager_ || !portalManager_->localized()) {
        galleryEntryCandidate_.reset();
        galleryExitSince_={};
        return;
    }
    // Enter/exit using the headset position relative to the rendered cylinder.
    // The outer hysteresis shell absorbs tracking noise near its walls.
    // Hysteresis prevents repeated scene loads at the boundary.
    const auto portals=portalManager_->visible();
    if(suppressedPortalId_ && !immersiveSceneActive_) {
        const auto it=std::find_if(portals.begin(),portals.end(),
            [&](const voxen::gallery::VisiblePortal& p){return p.id==*suppressedPortalId_;});
        if(it==portals.end())suppressedPortalId_.reset();
        else {
            const auto& pos=it->localPose.positionMeters;
            const float x=headPosition.x-pos[0],z=headPosition.z-pos[2];
            const float rearmRadius=0.57f*std::clamp(it->scale,0.1f,4.f);
            if(x*x+z*z>rearmRadius*rearmRadius) {
                suppressedPortalId_.reset();
                galleryEntryCandidate_.reset();
#ifdef __ANDROID__
                __android_log_print(ANDROID_LOG_INFO,"VoxenGallery","Completed cylinder re-enabled after moving away");
#endif
            }
        }
    }
    if(immersiveSceneActive_) {
        if(!immersivePortalId_)return; // explicit editing session
        const auto it=std::find_if(portals.begin(),portals.end(),
            [&](const voxen::gallery::VisiblePortal& p){return p.id==*immersivePortalId_;});
        if(it==portals.end()) { leaveImmersiveScene(); return; }
        const auto& p=it->localPose.positionMeters;
        const float dx=headPosition.x-p[0],dy=headPosition.y-p[1],dz=headPosition.z-p[2];
        if(voxen::gallery::insidePortalCylinder(it->localPose,it->scale,
                {headPosition.x,headPosition.y,headPosition.z},0.52f,0.96f)) {
            galleryExitSince_={};
            return;
        }
        const auto now=std::chrono::steady_clock::now();
        if(galleryExitSince_.time_since_epoch().count()==0) {
            galleryExitSince_=now;
            return;
        }
        if(now-galleryExitSince_>=std::chrono::milliseconds(900))
            leaveImmersiveScene();
        return;
    }
    const voxen::gallery::VisiblePortal* inside=nullptr;
    float bestDistance2=100000.f;
    for(const auto& portal:portals) {
        if(suppressedPortalId_ && portal.id==*suppressedPortalId_)continue;
        const auto& p=portal.localPose.positionMeters;
        const float dx=headPosition.x-p[0],dy=headPosition.y-p[1],dz=headPosition.z-p[2];
        const float d2=dx*dx+dz*dz;
        if(voxen::gallery::insidePortalCylinder(portal.localPose,portal.scale,
                {headPosition.x,headPosition.y,headPosition.z}) && d2<bestDistance2) {
            inside=&portal;
            bestDistance2=d2;
        }
    }
    if(!inside) {
        galleryEntryCandidate_.reset();
        galleryEntryArmed_=true;
        return;
    }
    if(!galleryEntryArmed_)return;
    const auto now=std::chrono::steady_clock::now();
    if(!galleryEntryCandidate_ || *galleryEntryCandidate_!=inside->id) {
        galleryEntryCandidate_=inside->id;
        galleryEntrySince_=now;
        return;
    }
    if(now-galleryEntrySince_<std::chrono::milliseconds(850))return;
    // Loading happens once after a stable dwell, never every frame.
    galleryEntryArmed_=false;
    const auto sceneId=inside->sceneId;
    galleryEntryCandidate_.reset();
    if(enterImmersiveScene(sceneId)) {
        immersivePortalId_=inside->id;
        galleryExitSince_={};
    } else {
#ifdef __ANDROID__
        __android_log_print(ANDROID_LOG_ERROR,"VoxenGallery","Portal entry failed scene=%s",sceneId.c_str());
#endif
#ifdef VOXEN_WITH_IMGUI
        imguiCarousel_.sceneStatus="Automatic portal entry failed";
#endif
    }
}

bool XrSwapchainRenderer::enterImmersiveScene(const voxen::gallery::SceneId& id) {
    if(immersiveSceneActive_ || !sceneRepository_) return false;
#ifdef __ANDROID__
    __android_log_print(ANDROID_LOG_INFO,"VoxenGallery","Portal enter request scene=%s",id.c_str());
#endif
    // Validate and parse before touching the current live scene.
    auto saved=sceneRepository_->loadScene(id);
    if(saved && saved->second.starts_with("TILT_SCENE_V1\\n")) {
        const auto filename=saved->second.substr(sizeof("TILT_SCENE_V1\\n")-1);
        if(filename.empty() || std::filesystem::path(filename).filename()!=filename ||
           (std::filesystem::path(filename).extension()!=".tilt" &&
             std::filesystem::path(filename).extension()!=".vxmesh"))return false;
#ifdef __ANDROID__
        const auto path=std::filesystem::path("/sdcard/Android/data/org.voxen.xr/files/tilts")/filename;
#else
        const auto path=std::filesystem::path("tilts")/filename;
#endif
        if(!std::filesystem::is_regular_file(path) || !activateTiltScene(path))return false;
        std::vector<PlasmaVoxen>{}.swap(voxens_);
        smokePaintDirty_=true;
#ifdef VOXEN_WITH_IMGUI
        imguiCarousel_.editMode=false;
        imguiCarousel_.visible=false;
        imguiCarousel_.musicPlaying=false;
#endif
        immersiveSceneActive_=true;
        galleryRevealStarted_={};
        transitionWhiteCoverage_=0.f;
        victoryExitAt_={};
        spikeProjectiles_.clear();
        spikeImpacts_.clear();
        return true;
    }
#ifdef __ANDROID__
    __android_log_print(saved?ANDROID_LOG_INFO:ANDROID_LOG_ERROR,"VoxenGallery",
        "Scene repository load: %s",saved?"found":"missing");
#endif
#ifdef VOXEN_WITH_GLB_IMPORT
    if(saved && saved->second.starts_with("GLB_SCENE_V1\n")) {
        const auto filename=saved->second.substr(sizeof("GLB_SCENE_V1\n")-1);
        // Only basename references from our auto-discovered scene directory.
        if(filename.empty() || std::filesystem::path(filename).filename()!=filename ||
           std::filesystem::path(filename).extension()!=".glb")return false;
        const auto path=glbAssetRoot_/"scenes"/filename;
        if(!std::filesystem::is_regular_file(path)) {
#ifdef __ANDROID__
            __android_log_print(ANDROID_LOG_ERROR,"VoxenGallery","GLB scene missing: %s",path.string().c_str());
#endif
            return false;
        }
#ifdef __ANDROID__
        __android_log_print(ANDROID_LOG_INFO,"VoxenGallery","Loading GLB scene: %s",path.string().c_str());
#endif
        // Decode on a worker. Vulkan allocations remain on the render thread
        // when the future is ready; never touch VkDevice from the worker.
        immersiveGlbDecodePath_=path;
        immersiveGlbDecoding_=true;
        immersiveGlbDecodeFuture_=std::async(std::launch::async,[path] {
            voxen::scene::gltf::Limits limits{};
            limits.maxFileBytes=256u*1024u*1024u;
            return voxen::scene::gltf::loadMeshGlb(path,limits);
        });
#ifdef __ANDROID__
        __android_log_print(ANDROID_LOG_INFO,"VoxenGLB","Async CPU decode started");
#endif
        std::vector<PlasmaVoxen>{}.swap(voxens_);
        smokePaintDirty_=true;
        glbPreview_=false;
        glbPlaced_=false; // enabled only after CPU decode and GPU upload
        glbInGallery_=false;
        glbScale_=1.f;
#ifdef VOXEN_WITH_IMGUI
        imguiCarousel_.editMode=false;
        imguiCarousel_.visible=false;
        imguiCarousel_.glbMaterialMode=0;
        imguiCarousel_.musicPlaying=false;
#endif
        immersiveSceneActive_=true;
        galleryRevealStarted_={};
        transitionWhiteCoverage_=0.f;
        victoryExitAt_={};
        spikeProjectiles_.clear();
        spikeImpacts_.clear();
        return true;
    }
#endif
    auto immersiveSnapshot=saved ? voxen::gallery::decodeRuntime(saved->second) : std::nullopt;
    if(!immersiveSnapshot)return false;
    // Enter with only the requested scene instances resident.
    std::vector<PlasmaVoxen>{}.swap(voxens_);
    smokePaintDirty_=true;
    if(!loadSavedScene(id)) return false;
    mechanicalCannonPreview_=immersiveSnapshot->sceneKind==1;
    mechanicalCannonStart_=std::chrono::steady_clock::now();
#ifdef VOXEN_WITH_IMGUI
    imguiCarousel_.editMode=false;
    imguiCarousel_.visible=false;
    imguiCarousel_.musicPlaying=immersiveSnapshot->musicPlaying;
    panelAimed_=false;
#endif
    immersiveSceneActive_=true;
    galleryRevealStarted_={};
    transitionWhiteCoverage_=0.f;
    victoryExitAt_={};
    spikeProjectiles_.clear();
    spikeImpacts_.clear();
    return true;
}

bool XrSwapchainRenderer::leaveImmersiveScene() {
    if(!immersiveSceneActive_) return false;
#ifdef VOXEN_WITH_IMGUI
    imguiCarousel_.musicPlaying=false;
#endif
    ambientMusic_.configure(0,false,0.f);
    mp3Library_.update(-1,false,0.f);
    deactivateTiltScene();
    // Release the per-scene CPU instance storage. Global pipelines, mesh
    // caches and descriptor allocations remain resident for now.
    std::vector<PlasmaVoxen>{}.swap(voxens_);
    smokePaintDirty_=true;
    lastVoxenValid_=false;
    physicsAccumulator_=0.f;
    immersiveSceneActive_=false;
#ifdef VOXEN_WITH_GLB_IMPORT
    if(glbPlaced_ && !glbInGallery_) {
        glbPlaced_=false;
        glbPreview_=false;
    }
#endif
    if(victoryExitAt_.time_since_epoch().count()!=0 && immersivePortalId_)
        suppressedPortalId_=immersivePortalId_;
    if(victoryExitAt_.time_since_epoch().count()!=0)
        galleryRevealStarted_=std::chrono::steady_clock::now();
    victoryExitAt_={};
    spikeProjectiles_.clear();
    spikeImpacts_.clear();
    mechanicalCannonPreview_=false;
#ifdef VOXEN_WITH_IMGUI
    imguiCarousel_.liquidRoom=false;
    imguiCarousel_.musicPlaying=false;
    // Gallery always returns to live Meta passthrough with cyan Sobel edges.
    // The next render tick releases the panorama texture and discards any
    // in-flight asynchronous decode by comparing the selected index.
    imguiCarousel_.panoramaSelected=-1;
    imguiCarousel_.backgroundSourceKind=0;
    imguiCarousel_.backgroundTargetSurface=-1;
    imguiCarousel_.videoSelected=-1;
    imguiCarousel_.wallSourceKind=0;
    imguiCarousel_.wallVideoSelected=-1;
    imguiCarousel_.mediaEditor.restore({});
    panoramaFadeActive_=false;
#endif
    immersivePortalId_.reset();
    galleryExitSince_={};
    galleryEntryArmed_=false; // do not re-enter until physically leaving the ring
    galleryEntryCandidate_.reset();
    return true;
}

bool XrSwapchainRenderer::saveCurrentScene() {
    if (!sceneRepository_) return false;
    voxen::gallery::SavedRuntime runtime;
    runtime.freeMedia=freeMedia_;
    runtime.voxens.reserve(voxens_.size());
    for (const auto& v : voxens_) {
        voxen::gallery::SavedVoxen saved;
        saved.preset=v.preset; saved.position=v.position; saved.velocity=v.velocity;
        saved.scale=v.scale; saved.hue=v.hue; saved.density=v.density;
        saved.speed=v.speed; saved.material=v.material;
        saved.strokeId=v.strokeId; saved.brushMotion=v.brushMotion;
        saved.brushMotionSpeed=v.brushMotionSpeed; saved.brushColorMode=v.brushColorMode;
        saved.brushColorCycle=v.brushColorCycle; saved.brushEndRgb=v.brushEndRgb;
        runtime.voxens.push_back(saved);
    }
#ifdef VOXEN_WITH_IMGUI
    const int panoramaIndex=imguiCarousel_.panoramaSelected;
    if(panoramaIndex>=0 && static_cast<std::size_t>(panoramaIndex)<panoramaNames_.size())
        runtime.panoramaFile=panoramaNames_[panoramaIndex];
    runtime.backgroundSourceKind=imguiCarousel_.backgroundSourceKind;
    const int videoIndex=imguiCarousel_.videoSelected;
    if(videoIndex>=0 && static_cast<std::size_t>(videoIndex)<imguiCarousel_.videoFiles.size())
        runtime.videoFile=imguiCarousel_.videoFiles[videoIndex];
    runtime.panoramaYawDegrees=imguiCarousel_.panoramaYawDegrees;
    runtime.panoramaHorizontalDegrees=imguiCarousel_.panoramaHorizontalDegrees;
    runtime.panoramaVerticalDegrees=imguiCarousel_.panoramaVerticalDegrees;
    runtime.liquidRoom=imguiCarousel_.liquidRoom;
    runtime.liquidOpacity=imguiCarousel_.liquidOpacity;
    runtime.wallShaderMode=imguiCarousel_.wallShaderMode;
    runtime.cycleWallShaders=imguiCarousel_.cycleWallShaders;
    runtime.differentShaderPerSurface=imguiCarousel_.differentShaderPerSurface;
    runtime.wallCycleSeconds=imguiCarousel_.wallCycleSeconds;
    runtime.musicSource=imguiCarousel_.musicSource;
    runtime.musicTrack=imguiCarousel_.musicTrack;
    runtime.musicFile=imguiCarousel_.musicFile;
    runtime.musicVolume=imguiCarousel_.musicVolume;
    runtime.musicPlaying=imguiCarousel_.musicPlaying;
    runtime.motionEnabled=imguiCarousel_.motionEnabled;
    runtime.motionMode=imguiCarousel_.motionMode;
    runtime.orbitRadius=imguiCarousel_.orbitRadius;
    runtime.orbitSpeed=imguiCarousel_.orbitSpeed;
    runtime.orbitRandomAxis=imguiCarousel_.orbitRandomAxis;
    runtime.motionGravity=imguiCarousel_.motionGravity;
    runtime.motionBounce=imguiCarousel_.motionBounce;
    runtime.particleMotionMode=imguiCarousel_.particleMotionMode;
    runtime.particleMotionSpeed=imguiCarousel_.particleMotionSpeed;
    runtime.particleColorCycle=imguiCarousel_.particleColorCycle;
    // Save stable Meta UUIDs; transient numeric XrSpace IDs cannot survive reload.
    for(const auto& [uuid,media]:imguiCarousel_.mediaEditor.assignments())
        runtime.surfaceMedia.push_back({uuid,media.kind,media.filename,media.shaderMode});
#endif
    // Invalid or newer editor settings should never make the entire scene unsavable.
    if(!voxen::gallery::sanitizeForSave(runtime)) return false;
    const auto payload=voxen::gallery::encodeRuntime(runtime);
    if(payload.empty()) return false;
    // SAVE overwrites a scene loaded for editing, rather than silently
    // creating a duplicate with a new identity and orphaning its portals.
    auto record=editingSavedSceneId_
        ? sceneRepository_->loadSceneMetadata(*editingSavedSceneId_).value_or(
            voxen::gallery::SceneRepository::newScene("Scene " + std::to_string(sceneIds_.size()+1)))
        : voxen::gallery::SceneRepository::newScene("Scene " + std::to_string(sceneIds_.size()+1));
    record.preview.materialPreset=voxens_.empty()?0u:
        static_cast<std::uint32_t>(voxens_.front().preset);
    // Lightweight proxy: bounding sphere and dominant preset, never a second
    // copy of the Vulkan mesh or full scene in gallery mode.
    if(!voxens_.empty()) {
        std::array<float,3> minP=voxens_.front().position;
        std::array<float,3> maxP=minP;
        for(const auto& v:voxens_) for(int k=0;k<3;++k) {
            minP[k]=std::min(minP[k],v.position[k]-v.scale);
            maxP[k]=std::max(maxP[k],v.position[k]+v.scale);
        }
        float radius2=0.f;
        for(int k=0;k<3;++k) {
            const float half=(maxP[k]-minP[k])*0.5f;
            radius2+=half*half;
        }
        record.preview.boundingRadiusMeters=std::clamp(std::sqrt(radius2),0.05f,99.f);
    }
    if(!sceneRepository_->saveScene(record,payload)) return false;
    editingSavedSceneId_=record.id;
    refreshSceneIndex();
    const auto it=std::find(sceneIds_.begin(),sceneIds_.end(),record.id);
    selectedSceneIndex_=it==sceneIds_.end()?0:static_cast<int>(it-sceneIds_.begin());
#ifdef VOXEN_WITH_IMGUI
    imguiCarousel_.selectedScene=selectedSceneIndex_;
#endif
    return true;
}

bool XrSwapchainRenderer::deleteSavedScene(const voxen::gallery::SceneId& id) {
    if(!sceneRepository_ || immersiveSceneActive_)return false;
    // Auto-imported GLB/Open Brush scenes need a persistent suppression
    // marker, otherwise refreshSceneIndex() immediately recreates them.
    // Keep the original user asset intact; only remove its gallery entry.
    std::filesystem::path suppressionMarker;
    if(const auto stored=sceneRepository_->loadScene(id)) {
        const auto& payload=stored->second;
        std::filesystem::path source;
#ifdef VOXEN_WITH_GLB_IMPORT
        if(payload.starts_with("GLB_SCENE_V1\n")) {
            const auto filename=payload.substr(sizeof("GLB_SCENE_V1\n")-1);
            if(filename.empty() || std::filesystem::path(filename).filename()!=filename)return false;
            source=glbAssetRoot_/"scenes"/filename;
        } else
#endif
        if(payload.starts_with("TILT_SCENE_V1\\n")) {
            const auto filename=payload.substr(sizeof("TILT_SCENE_V1\\n")-1);
            if(filename.empty() || std::filesystem::path(filename).filename()!=filename)return false;
#ifdef __ANDROID__
            source="/sdcard/Android/data/org.voxen.xr/files/tilts";
#else
            source="tilts";
#endif
            source/=filename;
        }
        if(!source.empty()) {
            suppressionMarker=source.string()+".voxen-deleted";
            std::ofstream marker(suppressionMarker,std::ios::trunc);
            if(!marker)return false;
            marker<<"Hidden from Voxen gallery\\n";
            if(!marker)return false;
        }
    }
    if(!sceneRepository_->deleteScene(id)) {
        if(!suppressionMarker.empty()) {
            std::error_code ec;
            std::filesystem::remove(suppressionMarker,ec);
        }
        return false;
    }
    refreshSceneIndex();
    if(portalManager_)portalManager_->reloadGallery();
    if(editingSavedSceneId_ && *editingSavedSceneId_==id)editingSavedSceneId_.reset();
    selectedPortalId_.reset();
    selectedSceneIndex_=sceneIds_.empty()?0:
        std::min(selectedSceneIndex_,static_cast<int>(sceneIds_.size()-1));
#ifdef VOXEN_WITH_IMGUI
    imguiCarousel_.selectedScene=selectedSceneIndex_;
#endif
    return true;
}

bool XrSwapchainRenderer::loadSavedScene(const voxen::gallery::SceneId& id) {
    if(!sceneRepository_) return false;
    auto stored=sceneRepository_->loadScene(id);
    if(!stored) return false;
    auto snapshot=voxen::gallery::decodeRuntime(stored->second);
    if(!snapshot) return false;
    std::vector<PlasmaVoxen> restored;
    restored.reserve(snapshot->voxens.size());
    for(const auto& v:snapshot->voxens) {
        PlasmaVoxen item;
        item.preset=v.preset; item.position=v.position; item.velocity=v.velocity;
        item.scale=std::max(0.18f,v.scale); item.hue=v.hue; item.density=v.density;
        item.speed=v.speed; item.material=v.material;
        item.strokeId=v.strokeId; item.brushMotion=v.brushMotion;
        item.brushMotionSpeed=v.brushMotionSpeed; item.brushColorMode=v.brushColorMode;
        item.brushColorCycle=v.brushColorCycle; item.brushEndRgb=v.brushEndRgb;
        restored.push_back(item);
    }
    voxens_=std::move(restored);
    freeMedia_=snapshot->freeMedia;
    draggedFreeMedia_.reset();
    nextBrushStrokeId_=1;
    for(const auto& v:voxens_)if(v.strokeId>=nextBrushStrokeId_)
        nextBrushStrokeId_=v.strokeId+1;
    placementHistory_.clear();
    smokePaintDirty_=true;
    lastVoxenValid_=false;
    physicsAccumulator_=0.f;
#ifdef VOXEN_WITH_IMGUI
    rescanPanoramaAssets();
    imguiCarousel_.backgroundSourceKind=snapshot->backgroundSourceKind;
    imguiCarousel_.backgroundTargetSurface=-1;
#ifdef __ANDROID__
    imguiCarousel_.videoFiles=scanVideoFiles();
#endif
    const auto videoMatch=std::find(imguiCarousel_.videoFiles.begin(),
        imguiCarousel_.videoFiles.end(),snapshot->videoFile);
    imguiCarousel_.videoSelected=snapshot->videoFile.empty() ||
        videoMatch==imguiCarousel_.videoFiles.end() ? -1 :
        static_cast<int>(videoMatch-imguiCarousel_.videoFiles.begin());
    const auto match=std::find(panoramaNames_.begin(),panoramaNames_.end(),snapshot->panoramaFile);
    imguiCarousel_.panoramaSelected=snapshot->panoramaFile.empty() ||
        match==panoramaNames_.end() ? -1 : static_cast<int>(match-panoramaNames_.begin());
    panoramaDecodedSelection_=-2; // force validation of restored selection next frame
    imguiCarousel_.panoramaYawDegrees=snapshot->panoramaYawDegrees;
    imguiCarousel_.panoramaHorizontalDegrees=snapshot->panoramaHorizontalDegrees;
    imguiCarousel_.panoramaVerticalDegrees=snapshot->panoramaVerticalDegrees;
    if(!snapshot->panoramaFile.empty() && match==panoramaNames_.end())
        imguiCarousel_.panoramaStatus="Saved panorama missing: "+snapshot->panoramaFile;
    imguiCarousel_.liquidRoom=snapshot->liquidRoom;
    imguiCarousel_.liquidOpacity=snapshot->liquidOpacity;
    imguiCarousel_.wallShaderMode=snapshot->wallShaderMode;
    imguiCarousel_.cycleWallShaders=snapshot->cycleWallShaders;
    imguiCarousel_.differentShaderPerSurface=snapshot->differentShaderPerSurface;
    imguiCarousel_.wallCycleSeconds=snapshot->wallCycleSeconds;
    imguiCarousel_.musicSource=snapshot->musicSource;
    imguiCarousel_.musicTrack=snapshot->musicTrack;
    imguiCarousel_.musicFile=snapshot->musicFile;
    imguiCarousel_.musicVolume=snapshot->musicVolume;
    // Restore the scene's saved music choice, including autoplay on load.
    imguiCarousel_.musicPlaying=snapshot->musicPlaying;
    imguiCarousel_.motionEnabled=snapshot->motionEnabled;
    imguiCarousel_.motionMode=snapshot->motionMode;
    imguiCarousel_.orbitRadius=snapshot->orbitRadius;
    imguiCarousel_.orbitSpeed=snapshot->orbitSpeed;
    imguiCarousel_.orbitRandomAxis=snapshot->orbitRandomAxis;
    imguiCarousel_.motionGravity=snapshot->motionGravity;
    imguiCarousel_.motionBounce=snapshot->motionBounce;
    imguiCarousel_.particleMotionMode=snapshot->particleMotionMode;
    imguiCarousel_.particleMotionSpeed=snapshot->particleMotionSpeed;
    imguiCarousel_.particleColorCycle=snapshot->particleColorCycle;
    voxen::ui::SurfaceMediaEditor::Assignments restoredMedia;
    for(const auto& media:snapshot->surfaceMedia)
        restoredMedia[media.uuid]={media.kind,media.filename,media.shaderMode};
    imguiCarousel_.mediaEditor.restore(std::move(restoredMedia));
    imguiCarousel_.mediaPlacementEnabled=false;
    imguiCarousel_.selectedFreeMedia=-1;
    imguiCarousel_.mediaDrag.cancel();
#endif
    return true;
}

XrSwapchainRenderer::~XrSwapchainRenderer() {
    shutdown();
}

void XrSwapchainRenderer::initialize(
    XrInstance instance,
    XrSystemId systemId,
    VkInstance vulkanInstance,
    ::XrSession session,
    VkDevice device,
    VkPhysicalDevice physicalDevice,
    VkQueue queue,
    uint32_t queueFamilyIndex) {
    session_ = session;
    device_ = device;
    physicalDevice_ = physicalDevice;
    queue_ = queue;

    for (VkFormat candidate : {VK_FORMAT_D32_SFLOAT, VK_FORMAT_D24_UNORM_S8_UINT}) {
        VkFormatProperties properties{};
        vkGetPhysicalDeviceFormatProperties(physicalDevice_, candidate, &properties);
        if (properties.optimalTilingFeatures & VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT) {
            depthFormat_ = candidate;
            break;
        }
    }
    if (depthFormat_ == VK_FORMAT_UNDEFINED) throw std::runtime_error("No Vulkan depth attachment format supported");
    queueFamilyIndex_ = queueFamilyIndex;

    VkPhysicalDeviceProperties gpuProps{};
    vkGetPhysicalDeviceProperties(physicalDevice_, &gpuProps);
    uint32_t familyCount = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(physicalDevice_, &familyCount, nullptr);
    std::vector<VkQueueFamilyProperties> families(familyCount);
    vkGetPhysicalDeviceQueueFamilyProperties(physicalDevice_, &familyCount, families.data());
    if (queueFamilyIndex_ < familyCount &&
        families[queueFamilyIndex_].timestampValidBits != 0 &&
        gpuProps.limits.timestampComputeAndGraphics == VK_TRUE) {
        VkQueryPoolCreateInfo qi{VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO};
        qi.queryType = VK_QUERY_TYPE_TIMESTAMP;
        qi.queryCount = 2;
        if (vkCreateQueryPool(device_, &qi, nullptr, &gpuTimestampPool_) == VK_SUCCESS)
            timestampPeriodNs_ = gpuProps.limits.timestampPeriod;
    }
    ambientMusic_.start();
    createCommandResources();
    createSwapchains(instance, systemId, session);
#ifdef VOXEN_WITH_IMGUI
    // CPU-side ImGui lifecycle only. GPU texture compositing is a separate step.
    // Do not claim the temporary GLSL panel has been replaced yet.
    if (ImGui::GetCurrentContext() == nullptr) {
        ImGui::CreateContext();
        imguiContextOwned_ = true;
    }
    ImGui::StyleColorsDark();
    auto& io = ImGui::GetIO();
    io.DisplaySize = ImVec2(512.0f, 672.0f);
    io.DeltaTime = 1.f / 72.f;
    io.IniFilename = nullptr;
    // Fetch the rasterized font atlas before the backend uploads it.
    io.Fonts->AddFontDefault();
    io.Fonts->Build();
    imguiSurface_.initialize(vulkanInstance,physicalDevice_,device_,queue_,queueFamilyIndex_);
#endif
    createPipeline();
    // Three shared meshes: high/medium/low detail, extracted only once.
    {
        auto upload=[&](const void* data,VkDeviceSize bytes,VkBufferUsageFlags usage,
                        VkBuffer& buffer,VkDeviceMemory& memory){
            VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};
            bi.size=bytes;bi.usage=usage;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;
            checkVk(vkCreateBuffer(device_,&bi,nullptr,&buffer),"vkCreateBuffer(mandelbulb)");
            VkMemoryRequirements req{};
            vkGetBufferMemoryRequirements(device_,buffer,&req);
            VkPhysicalDeviceMemoryProperties props{};
            vkGetPhysicalDeviceMemoryProperties(physicalDevice_,&props);
            uint32_t type=UINT32_MAX;
            for(uint32_t i=0;i<props.memoryTypeCount;i++){
                const auto flags=props.memoryTypes[i].propertyFlags;
                if((req.memoryTypeBits&(1u<<i)) &&
                   (flags&(VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT))==
                    (VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT)){
                    type=i;break;
                }
            }
            if(type==UINT32_MAX)throw std::runtime_error("No host-coherent Mandelbulb memory");
            VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
            ai.allocationSize=req.size;ai.memoryTypeIndex=type;
            checkVk(vkAllocateMemory(device_,&ai,nullptr,&memory),"vkAllocateMemory(mandelbulb)");
            checkVk(vkBindBufferMemory(device_,buffer,memory,0),"vkBindBufferMemory(mandelbulb)");
            void* dst=nullptr;
            checkVk(vkMapMemory(device_,memory,0,bytes,0,&dst),"vkMapMemory(mandelbulb)");
            std::memcpy(dst,data,static_cast<size_t>(bytes));
            vkUnmapMemory(device_,memory);
        };
        constexpr int resolutions[3]={44,28,16};
        for(int level=0;level<3;++level){
            const auto mesh=generateIndexedMandelbulbMesh(resolutions[level]);
            if(mesh.vertices.empty() || mesh.indices.empty())continue;
            const auto litVertices=buildMandelbulbLitVertices(mesh);
            auto& lod=mandelbulbLods_[level];
            const VkDeviceSize vb=litVertices.size()*sizeof(MandelbulbLitVertex);
            const VkDeviceSize ib=mesh.indices.size()*sizeof(uint32_t);
            upload(litVertices.data(),vb,VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,lod.vertexBuffer,lod.vertexMemory);
            upload(mesh.indices.data(),ib,VK_BUFFER_USAGE_INDEX_BUFFER_BIT,lod.indexBuffer,lod.indexMemory);
            lod.vertexCount=static_cast<uint32_t>(mesh.vertices.size());
            lod.indexCount=static_cast<uint32_t>(mesh.indices.size());
#ifdef __ANDROID__
            __android_log_print(ANDROID_LOG_INFO,"Voxen",
                "Mandelbulb LOD %d: grid=%d triangles=%u vertices=%u memory=%.2f MiB",
                level,resolutions[level],lod.indexCount/3,lod.vertexCount,
                double(vb+ib)/(1024.0*1024.0));
#endif
        }
    }
    createFramebuffers();
#ifdef VOXEN_WITH_GLB_IMPORT
    if(!pendingDemoGlb_.empty()) {
        loadDemoGlb(pendingDemoGlb_);
        pendingDemoGlb_.clear();
    }
#endif
}

void XrSwapchainRenderer::createCommandResources() {
    VkCommandPoolCreateInfo poolInfo{VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO};
    poolInfo.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
    poolInfo.queueFamilyIndex = queueFamilyIndex_;
    checkVk(vkCreateCommandPool(device_, &poolInfo, nullptr, &commandPool_), "vkCreateCommandPool");

    VkCommandBufferAllocateInfo allocInfo{VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO};
    allocInfo.commandPool = commandPool_;
    allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    allocInfo.commandBufferCount = 1;
    checkVk(vkAllocateCommandBuffers(device_, &allocInfo, &commandBuffer_), "vkAllocateCommandBuffers");

    VkFenceCreateInfo fenceInfo{VK_STRUCTURE_TYPE_FENCE_CREATE_INFO};
    checkVk(vkCreateFence(device_, &fenceInfo, nullptr, &fence_), "vkCreateFence");
}

void XrSwapchainRenderer::createSwapchains(
    XrInstance instance,
    XrSystemId systemId,
    ::XrSession session) {
    uint32_t formatCount = 0;
    checkXr(xrEnumerateSwapchainFormats(session, 0, &formatCount, nullptr), "xrEnumerateSwapchainFormats(count)");
    std::vector<int64_t> formats(formatCount);
    checkXr(xrEnumerateSwapchainFormats(session, formatCount, &formatCount, formats.data()), "xrEnumerateSwapchainFormats");

    const std::array<VkFormat, 3> preferred = {
        VK_FORMAT_R8G8B8A8_SRGB,
        VK_FORMAT_B8G8R8A8_SRGB,
        VK_FORMAT_R8G8B8A8_UNORM,
    };
    for (const auto candidate : preferred) {
        if (std::find(formats.begin(), formats.end(), static_cast<int64_t>(candidate)) != formats.end()) {
            colorFormat_ = candidate;
            break;
        }
    }
    if (colorFormat_ == VK_FORMAT_UNDEFINED) {
        throw std::runtime_error("No supported RGBA OpenXR swapchain format");
    }

    uint32_t viewCount = 0;
    checkXr(
        xrEnumerateViewConfigurationViews(
            instance, systemId, XR_VIEW_CONFIGURATION_TYPE_PRIMARY_STEREO, 0, &viewCount, nullptr),
        "xrEnumerateViewConfigurationViews(count)");
    if (viewCount != 2) {
        throw std::runtime_error("Voxen currently requires exactly two stereo views");
    }

    std::array<XrViewConfigurationView, 2> configs = {
        XrViewConfigurationView{XR_TYPE_VIEW_CONFIGURATION_VIEW},
        XrViewConfigurationView{XR_TYPE_VIEW_CONFIGURATION_VIEW},
    };
    checkXr(
        xrEnumerateViewConfigurationViews(
            instance,
            systemId,
            XR_VIEW_CONFIGURATION_TYPE_PRIMARY_STEREO,
            static_cast<uint32_t>(configs.size()),
            &viewCount,
            configs.data()),
        "xrEnumerateViewConfigurationViews");

    for (uint32_t eye = 0; eye < eyes_.size(); ++eye) {
        auto& target = eyes_[eye];
        target.width = static_cast<int32_t>(configs[eye].recommendedImageRectWidth);
        target.height = static_cast<int32_t>(configs[eye].recommendedImageRectHeight);

        XrSwapchainCreateInfo info{XR_TYPE_SWAPCHAIN_CREATE_INFO};
        info.usageFlags = XR_SWAPCHAIN_USAGE_COLOR_ATTACHMENT_BIT | XR_SWAPCHAIN_USAGE_TRANSFER_DST_BIT;
        info.format = static_cast<int64_t>(colorFormat_);
        info.sampleCount = 1;
        info.width = configs[eye].recommendedImageRectWidth;
        info.height = configs[eye].recommendedImageRectHeight;
        info.faceCount = 1;
        info.arraySize = 1;
        info.mipCount = 1;
        checkXr(xrCreateSwapchain(session, &info, &target.handle), "xrCreateSwapchain");

        uint32_t imageCount = 0;
        checkXr(xrEnumerateSwapchainImages(target.handle, 0, &imageCount, nullptr), "xrEnumerateSwapchainImages(count)");
        target.images.assign(imageCount, {XR_TYPE_SWAPCHAIN_IMAGE_VULKAN2_KHR});
        target.layouts.assign(imageCount, VK_IMAGE_LAYOUT_UNDEFINED);
        checkXr(
            xrEnumerateSwapchainImages(
                target.handle,
                imageCount,
                &imageCount,
                reinterpret_cast<XrSwapchainImageBaseHeader*>(target.images.data())),
            "xrEnumerateSwapchainImages");
    }
}

namespace {

struct Mat4 { float m[16]; };

struct ProceduralPushConstants {
    Mat4 mvp;
    float parameters[4]; // elapsed time, speed, spatial scale, reserved
};
static_assert(sizeof(ProceduralPushConstants) == 80);
struct VolumePushConstants {
    Mat4 mvp;
    float parameters[4];
    float eyeLocal[4];
};
static_assert(sizeof(VolumePushConstants)==96);

Mat4 multiply(const Mat4& a, const Mat4& b) {
    Mat4 r{};
    for (int col = 0; col < 4; ++col)
        for (int row = 0; row < 4; ++row)
            for (int k = 0; k < 4; ++k)
                r.m[col * 4 + row] += a.m[k * 4 + row] * b.m[col * 4 + k];
    return r;
}

Mat4 projection(const XrFovf& fov, float nearZ, float farZ) {
    const float l = std::tan(fov.angleLeft);
    const float r = std::tan(fov.angleRight);
    const float d = std::tan(fov.angleDown);
    const float u = std::tan(fov.angleUp);
    Mat4 m{};
    m.m[0] = 2.0F / (r - l);
    m.m[5] = 2.0F / (u - d);
    m.m[8] = (r + l) / (r - l);
    m.m[9] = (u + d) / (u - d);
    m.m[10] = -farZ / (farZ - nearZ);
    m.m[11] = -1.0F;
    m.m[14] = -(farZ * nearZ) / (farZ - nearZ);
    return m;
}

Mat4 viewMatrix(const XrPosef& pose) {
    // xrLocateViews returns the eye pose in reference-space coordinates.
    // The view matrix is the inverse rigid transform: R(conjugate(q)) * T(-p).
    const float x = -pose.orientation.x;
    const float y = -pose.orientation.y;
    const float z = -pose.orientation.z;
    const float w = pose.orientation.w;

    Mat4 rot{};
    rot.m[0]=1-2*y*y-2*z*z; rot.m[1]=2*x*y+2*z*w; rot.m[2]=2*x*z-2*y*w;
    rot.m[4]=2*x*y-2*z*w; rot.m[5]=1-2*x*x-2*z*z; rot.m[6]=2*y*z+2*x*w;
    rot.m[8]=2*x*z+2*y*w; rot.m[9]=2*y*z-2*x*w; rot.m[10]=1-2*x*x-2*y*y;
    rot.m[15]=1.0F;

    Mat4 t{};
    t.m[0]=t.m[5]=t.m[10]=t.m[15]=1.0F;
    t.m[12]=-pose.position.x;
    t.m[13]=-pose.position.y;
    t.m[14]=-pose.position.z;
    return multiply(rot, t);
}

Mat4 modelMatrix(float x = 0.0F, float y = 0.0F, float scale = 0.25F, float z = -1.5F, float yaw = 0.0F) {
    Mat4 m{};
    const float c = std::cos(yaw), si = std::sin(yaw);
    m.m[0]=c*scale; m.m[2]=-si*scale;
    m.m[5]=scale;
    m.m[8]=si*scale; m.m[10]=c*scale;
    m.m[12]=x;
    m.m[13]=y;
    m.m[15]=1.0F;
    m.m[14]=z;
    return m;
}

// Room surfaces arrive from the Scene provider in LOCAL space (meters).
// Transform the quad's local XY coordinates into the oriented tracked plane.
Mat4 surfaceModel(const voxen::scene::EnvironmentSurface& surface) {
    const auto& q=surface.orientation;
    const float x=q[0],y=q[1],z=q[2],w=q[3];
    Mat4 m{};
    m.m[0]=(1.f-2.f*(y*y+z*z))*surface.halfExtents[0];
    m.m[1]=(2.f*(x*y+z*w))*surface.halfExtents[0];
    m.m[2]=(2.f*(x*z-y*w))*surface.halfExtents[0];
    m.m[4]=(2.f*(x*y-z*w))*surface.halfExtents[1];
    m.m[5]=(1.f-2.f*(x*x+z*z))*surface.halfExtents[1];
    m.m[6]=(2.f*(y*z+x*w))*surface.halfExtents[1];
    m.m[8]=2.f*(x*z+y*w);
    m.m[9]=2.f*(y*z-x*w);
    m.m[10]=1.f-2.f*(x*x+y*y);
    m.m[12]=surface.center[0];
    m.m[13]=surface.center[1];
    m.m[14]=surface.center[2];
    m.m[15]=1.f;
    return m;
}

// A slender cube aligned with the controller's local -Z aiming direction.
Mat4 laserMatrix(const XrPosef& pose, float distance) {
    const auto& q = pose.orientation;
    const float dx = -2.0F * (q.x*q.z + q.w*q.y);
    const float dy = -2.0F * (q.y*q.z - q.w*q.x);
    const float dz = -(1.0F - 2.0F * (q.x*q.x + q.y*q.y));
    // Take a perpendicular sideways basis, then a second perpendicular axis.
    float sx = dz, sy = 0.0F, sz = -dx;
    const float sl = std::sqrt(sx*sx + sz*sz);
    if (sl < 0.001F) { sx=1.0F; sy=0.0F; sz=0.0F; }
    else { sx /= sl; sz /= sl; }
    const float ux = dy*sz - dz*sy;
    const float uy = dz*sx - dx*sz;
    const float uz = dx*sy - dy*sx;
    constexpr float width = 0.006F;
    Mat4 m{};
    m.m[0]=sx*width; m.m[1]=sy*width; m.m[2]=sz*width;
    m.m[4]=ux*width; m.m[5]=uy*width; m.m[6]=uz*width;
    m.m[8]=dx*distance; m.m[9]=dy*distance; m.m[10]=dz*distance;
    m.m[12]=pose.position.x+dx*distance*0.5F;
    m.m[13]=pose.position.y+dy*distance*0.5F;
    m.m[14]=pose.position.z+dz*distance*0.5F;
    m.m[15]=1.0F;
    return m;
}

VkShaderModule makeShader(VkDevice device, const std::uint8_t* bytes, std::size_t size) {
    VkShaderModuleCreateInfo info{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};
    info.codeSize = size;
    info.pCode = reinterpret_cast<const uint32_t*>(bytes);
    VkShaderModule module = VK_NULL_HANDLE;
    checkVk(vkCreateShaderModule(device, &info, nullptr, &module), "vkCreateShaderModule");
    return module;
}

} // namespace

// Mesh edges are uploaded once and the changing anchor pose is applied by MVP.
static Mat4 meshPoseMatrix(const XrPosef& pose) {
    voxen::scene::EnvironmentSurface proxy{};
    proxy.center={pose.position.x,pose.position.y,pose.position.z};
    proxy.orientation={pose.orientation.x,pose.orientation.y,pose.orientation.z,pose.orientation.w};
    proxy.halfExtents={1.f,1.f};
    return surfaceModel(proxy);
}

void XrSwapchainRenderer::setSceneMeshes(const std::vector<MeshGeometry>& meshes) {
    if(meshes.empty())return;
    // The captured mesh is immutable after Meta Scene discovery. Never rebuild
    // its world-space collision grid on a timer: that causes a visible periodic
    // frame-time spike even when no Voxen is being rendered.
    // The renderer's mesh pose is still refreshed every XR frame.
    const auto& current=meshes.front();
    meshWirePose_=current.pose;
    if(lastCollisionMeshVertices_==current.vertices &&
       lastCollisionMeshIndices_==current.indices)return;
    lastCollisionMeshVertices_=current.vertices;
    lastCollisionMeshIndices_=current.indices;
    // Cache world-space triangles for physics; never read transient XR mesh pointers
    // during the simulation. Scene meshes may be absent until capture completes.
    roomCollisionTriangles_.clear();
    roomCollisionGrid_.clear();
    for(const auto& part:meshes){
        if(!part.vertices || !part.indices)continue;
        const auto& q=part.pose.orientation;
        const auto& origin=part.pose.position;
        auto world=[&](const XrVector3f& p)->std::array<float,3>{
            const float tx=2.f*(q.y*p.z-q.z*p.y);
            const float ty=2.f*(q.z*p.x-q.x*p.z);
            const float tz=2.f*(q.x*p.y-q.y*p.x);
            return {p.x+q.w*tx+(q.y*tz-q.z*ty)+origin.x,
                    p.y+q.w*ty+(q.z*tx-q.x*tz)+origin.y,
                    p.z+q.w*tz+(q.x*ty-q.y*tx)+origin.z};
        };
        for(size_t i=0;i+2<part.indices->size();i+=3){
            const auto a=(*part.indices)[i],b=(*part.indices)[i+1],c=(*part.indices)[i+2];
            if(a>=part.vertices->size()||b>=part.vertices->size()||c>=part.vertices->size())continue;
            const auto wa=world((*part.vertices)[a]),wb=world((*part.vertices)[b]),
                wc=world((*part.vertices)[c]);
            const float ux=wb[0]-wa[0],uy=wb[1]-wa[1],uz=wb[2]-wa[2];
            const float vx=wc[0]-wa[0],vy=wc[1]-wa[1],vz=wc[2]-wa[2];
            const float nx=uy*vz-uz*vy,ny=uz*vx-ux*vz,nz=ux*vy-uy*vx;
            const float n2=nx*nx+ny*ny+nz*nz;
            // Keep near-vertical walls and near-horizontal ceiling candidates.
            if(n2<1e-10f || (ny*ny>0.25f*n2 && ny*ny<0.75f*n2))continue;
            roomCollisionTriangles_.push_back({wa,wb,wc});
        }
    }
    // Index each triangle in a 0.5m spatial grid, once per mesh update.
    // Per-voxel collision checks then visit only overlapping cells.
    constexpr float cellSize=0.5f;
    for(uint32_t i=0;i<roomCollisionTriangles_.size();++i){
        const auto& t=roomCollisionTriangles_[i];
        std::array<int,3> lo{},hi{};
        for(int k=0;k<3;++k){
            lo[k]=static_cast<int>(std::floor(std::min({t.a[k],t.b[k],t.c[k]})/cellSize));
            hi[k]=static_cast<int>(std::floor(std::max({t.a[k],t.b[k],t.c[k]})/cellSize));
        }
        // Huge malformed triangles are excluded from the index for safety.
        if((int64_t(hi[0])-lo[0]+1)*(int64_t(hi[1])-lo[1]+1)*
           (int64_t(hi[2])-lo[2]+1)>4096)continue;
        for(int x=lo[0];x<=hi[0];++x)
            for(int y=lo[1];y<=hi[1];++y)
                for(int z=lo[2];z<=hi[2];++z)
                    roomCollisionGrid_[{x,y,z}].push_back(i);
    }
    if(meshes.empty())return;
    const auto& mesh=meshes.front();
    meshWirePose_=mesh.pose;
    if(meshDepthBuffer_!=VK_NULL_HANDLE || !mesh.vertices || !mesh.indices ||
       mesh.vertices->empty() || mesh.indices->empty())return;
    const auto& indices=*mesh.indices;
    const auto& vertices=*mesh.vertices;
    std::vector<XrVector3f> triangles;
    std::vector<XrVector3f> lines;
    triangles.reserve(indices.size());
    lines.reserve(indices.size()*2);
    for(size_t i=0;i+2<indices.size();i+=3){
        uint32_t a=indices[i],b=indices[i+1],c=indices[i+2];
        if(a>=vertices.size()||b>=vertices.size()||c>=vertices.size())continue;
        triangles.push_back(vertices[a]);triangles.push_back(vertices[b]);triangles.push_back(vertices[c]);
        lines.push_back(vertices[a]);lines.push_back(vertices[b]);
        lines.push_back(vertices[b]);lines.push_back(vertices[c]);
        lines.push_back(vertices[c]);lines.push_back(vertices[a]);
    }
    if(triangles.empty())return;
    VkPhysicalDeviceMemoryProperties properties{};
    vkGetPhysicalDeviceMemoryProperties(physicalDevice_,&properties);
    auto upload=[&](const std::vector<XrVector3f>& src,VkBuffer& buffer,VkDeviceMemory& memory) {
        const VkDeviceSize bytes=src.size()*sizeof(XrVector3f);
        VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};
        bi.size=bytes;bi.usage=VK_BUFFER_USAGE_VERTEX_BUFFER_BIT;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;
        checkVk(vkCreateBuffer(device_,&bi,nullptr,&buffer),"vkCreateBuffer(scene mesh)");
        VkMemoryRequirements requirements{};
        vkGetBufferMemoryRequirements(device_,buffer,&requirements);
        uint32_t memoryType=UINT32_MAX;
        for(uint32_t i=0;i<properties.memoryTypeCount;i++){
            auto flags=properties.memoryTypes[i].propertyFlags;
            if((requirements.memoryTypeBits&(1u<<i)) &&
                (flags&(VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT))==
                (VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT)){
                memoryType=i;break;
            }
        }
        if(memoryType==UINT32_MAX)throw std::runtime_error("No coherent scene mesh memory");
        VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
        ai.allocationSize=requirements.size;ai.memoryTypeIndex=memoryType;
        checkVk(vkAllocateMemory(device_,&ai,nullptr,&memory),"vkAllocateMemory(scene mesh)");
        checkVk(vkBindBufferMemory(device_,buffer,memory,0),"vkBindBufferMemory(scene mesh)");
        void* mapped=nullptr;
        checkVk(vkMapMemory(device_,memory,0,bytes,0,&mapped),"vkMapMemory(scene mesh)");
        std::memcpy(mapped,src.data(),static_cast<size_t>(bytes));
        vkUnmapMemory(device_,memory);
    };
    upload(triangles,meshDepthBuffer_,meshDepthMemory_);
    meshDepthVertexCount_=static_cast<uint32_t>(triangles.size());
    upload(lines,meshWireBuffer_,meshWireMemory_);
    meshWireVertexCount_=static_cast<uint32_t>(lines.size());
#ifdef __ANDROID__
    __android_log_print(ANDROID_LOG_INFO,"VoxenScene",
        "Scene depth upload: triangles=%u wire=%u",meshDepthVertexCount_/3,meshWireVertexCount_);
#endif
}

void XrSwapchainRenderer::createPipeline() {
    VkAttachmentDescription color{};
    color.format = colorFormat_;
    color.samples = VK_SAMPLE_COUNT_1_BIT;
    color.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
    color.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    color.initialLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    color.finalLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

    VkAttachmentDescription depth{};
    depth.format = depthFormat_;
    depth.samples = VK_SAMPLE_COUNT_1_BIT;
    depth.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
    depth.storeOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
    depth.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    depth.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
    depth.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    depth.finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

    VkAttachmentReference ref{0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL};
    VkAttachmentReference depthRef{1, VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL};
    VkSubpassDescription subpass{};
    subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
    subpass.colorAttachmentCount = 1;
    subpass.pColorAttachments = &ref;
    subpass.pDepthStencilAttachment = &depthRef;

    VkRenderPassCreateInfo rp{VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO};
    const VkAttachmentDescription attachments[] = {color, depth};
    rp.attachmentCount = 2; rp.pAttachments = attachments;
    rp.subpassCount = 1; rp.pSubpasses = &subpass;
    checkVk(vkCreateRenderPass(device_, &rp, nullptr, &renderPass_), "vkCreateRenderPass");

    VkPushConstantRange push{};
    push.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
    push.size = 128; // MVP and four vec4s for embedded procedural materials.
    VkPipelineLayoutCreateInfo pli{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
    pli.pushConstantRangeCount = 1; pli.pPushConstantRanges = &push;
    checkVk(vkCreatePipelineLayout(device_, &pli, nullptr, &pipelineLayout_), "vkCreatePipelineLayout");

#ifdef VOXEN_WITH_IMGUI
    // The offscreen texture descriptor layout is created by ImGuiSurface.
    VkPushConstantRange panelPush{};
    panelPush.stageFlags=VK_SHADER_STAGE_VERTEX_BIT;
    panelPush.size=sizeof(ProceduralPushConstants);
    VkDescriptorSetLayout uiSetLayout=imguiSurface_.descriptorLayout();
    VkPipelineLayoutCreateInfo panelInfo{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
    panelInfo.setLayoutCount=1; panelInfo.pSetLayouts=&uiSetLayout;
    panelInfo.pushConstantRangeCount=1;panelInfo.pPushConstantRanges=&panelPush;
    checkVk(vkCreatePipelineLayout(device_,&panelInfo,nullptr,&imguiPanelPipelineLayout_),"vkCreatePipelineLayout(imgui)");
#endif
#ifdef VOXEN_WITH_GLB_IMPORT
    VkDescriptorSetLayoutBinding binding{};
    binding.binding=0;binding.descriptorType=VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    binding.descriptorCount=1;binding.stageFlags=VK_SHADER_STAGE_FRAGMENT_BIT;
    VkDescriptorSetLayoutCreateInfo info{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};
    info.bindingCount=1;info.pBindings=&binding;
    checkVk(vkCreateDescriptorSetLayout(device_,&info,nullptr,&glbTextureSetLayout_),"glb set layout");
    VkPipelineLayoutCreateInfo texLayout{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
    texLayout.setLayoutCount=1;texLayout.pSetLayouts=&glbTextureSetLayout_;
    texLayout.pushConstantRangeCount=1;texLayout.pPushConstantRanges=&push;
    checkVk(vkCreatePipelineLayout(device_,&texLayout,nullptr,&glbTexturePipelineLayout_),"glb pipeline layout");
#endif
    // Panorama uses a sampled image and 48-byte per-eye orientation/FOV parameters.
    // Descriptor allocation and texture upload are separate from pipeline creation.
    {
        VkDescriptorSetLayoutBinding sampler{};
        sampler.binding=0;
        sampler.descriptorType=VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        sampler.descriptorCount=1;
        sampler.stageFlags=VK_SHADER_STAGE_FRAGMENT_BIT;
        VkDescriptorSetLayoutCreateInfo ci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};
        ci.bindingCount=1;
        ci.pBindings=&sampler;
        checkVk(vkCreateDescriptorSetLayout(device_,&ci,nullptr,&panoramaSetLayout_),
                "panorama descriptor layout");
        VkPushConstantRange range{};
        range.stageFlags=VK_SHADER_STAGE_FRAGMENT_BIT;
        range.offset=0;
        range.size=48;
        VkPipelineLayoutCreateInfo layout{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
        layout.setLayoutCount=1;
        layout.pSetLayouts=&panoramaSetLayout_;
        layout.pushConstantRangeCount=1;
        layout.pPushConstantRanges=&range;
        checkVk(vkCreatePipelineLayout(device_,&layout,nullptr,&panoramaPipelineLayout_),
                "panorama pipeline layout");
    }
    {
        VkPushConstantRange range{};
        range.stageFlags=VK_SHADER_STAGE_VERTEX_BIT|VK_SHADER_STAGE_FRAGMENT_BIT;
        range.size=sizeof(ProceduralPushConstants);
        VkPipelineLayoutCreateInfo info{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
        info.setLayoutCount=1;
        info.pSetLayouts=&panoramaSetLayout_;
        info.pushConstantRangeCount=1;
        info.pPushConstantRanges=&range;
        checkVk(vkCreatePipelineLayout(device_,&info,nullptr,&galleryPicturePipelineLayout_),"gallery picture layout");
    }
    {
        auto range = voxen::render::openbrush::dotsCameraPushRange();
        VkPipelineLayoutCreateInfo ci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
        ci.pushConstantRangeCount=1;
        ci.pPushConstantRanges=&range;
        checkVk(vkCreatePipelineLayout(device_, &ci, nullptr, &openbrushDotsPipelineLayout_),
                "openbrush Dots pipeline layout");
    }
    {
        VkPushConstantRange range{VK_SHADER_STAGE_VERTEX_BIT,0,64};
        VkPipelineLayoutCreateInfo ci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
        ci.pushConstantRangeCount=1;ci.pPushConstantRanges=&range;
        checkVk(vkCreatePipelineLayout(device_,&ci,nullptr,&openbrushMeshPipelineLayout_),
                "openbrush mesh pipeline layout");
    }
    {
        // Smoke uses UV0.xyzw, per-eye billboard axes and a sampled MainTex.
        VkPushConstantRange range{VK_SHADER_STAGE_VERTEX_BIT,0,
            static_cast<std::uint32_t>(sizeof(voxen::render::openbrush::SmokeCameraPush))};
        VkPipelineLayoutCreateInfo ci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
        ci.setLayoutCount=1;ci.pSetLayouts=&panoramaSetLayout_;
        ci.pushConstantRangeCount=1;ci.pPushConstantRanges=&range;
        checkVk(vkCreatePipelineLayout(device_,&ci,nullptr,&openbrushSmokePipelineLayout_),
                "openbrush Smoke pipeline layout");
    }
    // Shared render pass and push constants.
    auto buildPipeline = [this](const std::uint8_t* vb, std::size_t vsz,
                             const std::uint8_t* fb, std::size_t fsz,
                             VkPipeline& out,bool procedural=false) {
        VkShaderModule vs = makeShader(device_, vb, vsz);
        VkShaderModule fs = makeShader(device_, fb, fsz);
        VkPipelineShaderStageCreateInfo stages[2]{};
        stages[0] = {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO};
        stages[0].stage=VK_SHADER_STAGE_VERTEX_BIT; stages[0].module=vs; stages[0].pName="main";
        stages[1] = {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO};
        stages[1].stage=VK_SHADER_STAGE_FRAGMENT_BIT; stages[1].module=fs; stages[1].pName="main";
        VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};
        VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};
        ia.topology = (&out==&meshWirePipeline_ || &out==&voxenAttractorPipeline_) ? VK_PRIMITIVE_TOPOLOGY_LINE_LIST : VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
        VkVertexInputBindingDescription binding{0,sizeof(XrVector3f),VK_VERTEX_INPUT_RATE_VERTEX};
        VkVertexInputAttributeDescription attribute{0,0,VK_FORMAT_R32G32B32_SFLOAT,0};
        VkVertexInputAttributeDescription litAttributes[2]{
            {0,0,VK_FORMAT_R32G32B32_SFLOAT,0},
            {1,0,VK_FORMAT_R32G32B32_SFLOAT,sizeof(XrVector3f)}
        };
        if(&out==&meshWirePipeline_ || &out==&meshDepthPipeline_ || &out==&voxenMandelbulbPipeline_ || &out==&voxenMandelbulbLitPipeline_
#ifdef VOXEN_WITH_GLB_IMPORT
           || &out==&glbPipeline_ || &out==&glbOriginalPipeline_ || &out==&glbTexturedPipeline_
#endif
        ) {
            binding.stride=sizeof(MandelbulbLitVertex);
            vi.vertexBindingDescriptionCount=1;
            vi.pVertexBindingDescriptions=&binding;
            vi.vertexAttributeDescriptionCount=(&out==&voxenMandelbulbLitPipeline_
#ifdef VOXEN_WITH_GLB_IMPORT
            || &out==&glbPipeline_ || &out==&glbOriginalPipeline_ || &out==&glbTexturedPipeline_
#endif
            ) ? 2 : 1;
            vi.pVertexAttributeDescriptions=(&out==&voxenMandelbulbLitPipeline_
#ifdef VOXEN_WITH_GLB_IMPORT
            || &out==&glbPipeline_ || &out==&glbOriginalPipeline_ || &out==&glbTexturedPipeline_
#endif
            ) ? litAttributes : &attribute;
            if(&out==&meshWirePipeline_ || &out==&meshDepthPipeline_)binding.stride=sizeof(XrVector3f);
        }
#ifdef VOXEN_WITH_GLB_IMPORT
        VkVertexInputAttributeDescription texAttrs[3]{
            {0,0,VK_FORMAT_R32G32B32_SFLOAT,0},{1,0,VK_FORMAT_R32G32B32_SFLOAT,12},
            {2,0,VK_FORMAT_R32G32_SFLOAT,24}};
        if(&out==&glbPipeline_ || &out==&glbOriginalPipeline_ ||
           &out==&glbTexturedPipeline_)binding.stride=32;
        if(procedural || &out==&glbTexturedPipeline_) {
            vi.vertexBindingDescriptionCount=1;
            binding.stride=32;
            vi.pVertexBindingDescriptions=&binding;
            vi.vertexAttributeDescriptionCount=3;
            vi.pVertexAttributeDescriptions=texAttrs;
        }
#endif
        auto dotsBinding = voxen::render::openbrush::dotsInstanceBinding();
        auto dotsAttributes = voxen::render::openbrush::dotsInstanceAttributes();
        auto meshBinding = voxen::render::openbrush::meshBinding();
        auto meshAttributes = voxen::render::openbrush::meshAttributes();
        // All native brush vertex shaders consume the packed MeshVertex stream.
        // Without these bindings Vulkan supplies zero/default attributes,
        // making the animated brushes invisible despite valid draw calls.
        if (&out == &openbrushMeshPipeline_ || &out == &openbrushSmokePipeline_ ||
            &out == &openbrushFirePipeline_ || &out == &openbrushSunPipeline_ || &out == &openbrushChaosCityPipeline_ || &out == &openbrushSnowPipeline_ ||
            &out == &openbrushEmbersPipeline_ || &out == &openbrushBubblesPipeline_ ||
            &out == &openbrushLightningPipeline_ || &out == &openbrushNeonTrailsPipeline_ ||
            &out == &openbrushMagicDustPipeline_ || &out == &openbrushChromaticWavePipeline_ ||
            &out == &openbrushElectricityPipeline_) {
            vi.vertexBindingDescriptionCount=1;
            vi.pVertexBindingDescriptions=&meshBinding;
            vi.vertexAttributeDescriptionCount=static_cast<uint32_t>(meshAttributes.size());
            vi.pVertexAttributeDescriptions=meshAttributes.data();
        }
        if (&out == &openbrushDotsPipeline_) {
            vi.vertexBindingDescriptionCount=1;
            vi.pVertexBindingDescriptions=&dotsBinding;
            vi.vertexAttributeDescriptionCount=static_cast<uint32_t>(dotsAttributes.size());
            vi.pVertexAttributeDescriptions=dotsAttributes.data();
        }
        VkPipelineViewportStateCreateInfo vp{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};
        vp.viewportCount=1; vp.scissorCount=1;
        VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};
        rs.polygonMode=VK_POLYGON_MODE_FILL; rs.cullMode=VK_CULL_MODE_NONE;
        rs.frontFace=VK_FRONT_FACE_COUNTER_CLOCKWISE; rs.lineWidth=1.0F;
        VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};
        ms.rasterizationSamples=VK_SAMPLE_COUNT_1_BIT;
        VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};
        ds.depthTestEnable = VK_TRUE;
        ds.depthWriteEnable = (&out == &laserPipeline_ || &out == &liquidRoomPipeline_ || &out == &solidWallPipeline_ || &out == &voxenPlasmaPipeline_ || &out == &voxenSpheresPipeline_ || &out == &voxenMandelbulbPipeline_ || &out == &organicSpherePipeline_ || &out == &torusKnotPipeline_ || &out == &spikeBloomPipeline_ || &out == &jellyfishPipeline_ || &out == &earthwormPipeline_ || &out == &cloudPipeline_ || &out == &metaballsPipeline_ || &out == &voxenAttractorPipeline_ || &out == &meshWirePipeline_ || &out == &handOutlinePipeline_ || &out == &carouselPipeline_ || &out == &galleryPortalPipeline_ || &out == &organicSpherePipeline_
#ifdef VOXEN_WITH_IMGUI
        || &out == &imguiPanelPipeline_
#endif
        ) ? VK_FALSE : VK_TRUE;
        // Translucent particle layers must not write depth: otherwise the first
        // flake/bubble occludes later translucent layers in the same eye.
        if (&out==&openbrushSmokePipeline_ || &out==&openbrushFirePipeline_ || &out==&openbrushSunPipeline_ ||
            &out==&openbrushSnowPipeline_ || &out==&openbrushEmbersPipeline_ ||
            &out==&openbrushBubblesPipeline_ || &out==&openbrushMeshPipeline_ ||
            &out==&openbrushLightningPipeline_ || &out==&openbrushNeonTrailsPipeline_ ||
            &out==&openbrushMagicDustPipeline_ || &out==&openbrushChromaticWavePipeline_ ||
            &out==&openbrushElectricityPipeline_)
            ds.depthWriteEnable=VK_FALSE;
        // Opaque architecture writes depth so nearer buildings occlude farther ones.
        if (&out==&openbrushChaosCityPipeline_) {
            ds.depthTestEnable=VK_TRUE;
            ds.depthWriteEnable=VK_TRUE;
        }
        if (&out == &panoramaPipeline_) ds.depthTestEnable=VK_FALSE;
        if (&out == &carouselPipeline_
#ifdef VOXEN_WITH_IMGUI
            || &out == &imguiPanelPipeline_
#endif
        ) ds.depthTestEnable=VK_FALSE;
        if(&out==&meshDepthPipeline_){
            ds.depthTestEnable=VK_TRUE;
            ds.depthWriteEnable=VK_TRUE;
        }
        // Solid 3D Voxen must occlude their own rear faces and other objects.
        // Leave the explicitly volumetric/plasma, raymarched and overlay
        // pipelines on their legacy blending paths.
        const bool solidVoxen =
            &out==&organicSpherePipeline_ || &out==&torusKnotPipeline_ ||
            &out==&spikeBloomPipeline_ || &out==&jellyfishPipeline_ || &out==&tentacleCreaturePipeline_ || &out==&tentacleCreaturePipeline_ ||
            &out==&earthwormPipeline_ || &out==&cloudPipeline_ ||
            &out==&metaballsPipeline_ || &out==&voxenMandelbulbLitPipeline_ ||
            &out==&mechanicalCannonPipeline_
#ifdef VOXEN_WITH_GLB_IMPORT
            || &out==&glbPipeline_ || &out==&glbOriginalPipeline_ || &out==&glbTexturedPipeline_
#endif
            ;
        if(solidVoxen) ds.depthWriteEnable=VK_TRUE;
        if(&out==&surfacePicturePipeline_)ds.depthWriteEnable=VK_TRUE;
        if(&out==&surfacePreviewPipeline_)ds.depthWriteEnable=VK_FALSE;
        if(&out==&panoramaPipeline_ || &out==&openbrushDotsPipeline_ || &out==&openbrushSmokePipeline_)ds.depthWriteEnable=VK_FALSE;
        ds.depthCompareOp = VK_COMPARE_OP_LESS_OR_EQUAL;
        VkPipelineColorBlendAttachmentState blend{}; blend.colorWriteMask=0xF;
        if (&out == &liquidRoomPipeline_ || &out == &solidWallPipeline_ || &out == &matrixRainPipeline_ || &out == &heppGlowPipeline_ || &out == &phiFieldPipeline_ || &out == &soundDemoPipeline_ || &out == &midnightRidePipeline_ || &out == &rainbowSpiralPipeline_ || &out == &mobiusSpiralPipeline_ || &out == &thereminWavePipeline_ || &out == &geometricKaleidoscopePipeline_ || &out == &mandelbrotZoomPipeline_ || &out == &voxenPlasmaPipeline_ || &out == &voxenSpheresPipeline_ || &out == &voxenAttractorPipeline_ || &out == &meshWirePipeline_ || &out == &handOutlinePipeline_ || &out == &carouselPipeline_ || &out == &galleryPortalPipeline_ || &out == &galleryCylinderPipeline_ || &out == &galleryCylinderMatrixPipeline_ || &out == &galleryCylinderOceanPipeline_ || &out == &galleryCylinderLiquidPipeline_ || &out == &panoramaPipeline_ || &out == &surfacePreviewPipeline_
#ifdef VOXEN_WITH_IMGUI
            || &out == &imguiPanelPipeline_
#endif
        ) {
            blend.blendEnable=VK_TRUE;
            blend.srcColorBlendFactor=VK_BLEND_FACTOR_SRC_ALPHA;
            blend.dstColorBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
            blend.colorBlendOp=VK_BLEND_OP_ADD;
            blend.srcAlphaBlendFactor=VK_BLEND_FACTOR_ONE;
            blend.dstAlphaBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
            blend.alphaBlendOp=VK_BLEND_OP_ADD;
        }
        if (&out==&openbrushSmokePipeline_ || &out==&openbrushFirePipeline_ || &out==&openbrushSnowPipeline_ || &out==&openbrushEmbersPipeline_ || &out==&openbrushBubblesPipeline_ ||
            &out==&openbrushLightningPipeline_ || &out==&openbrushNeonTrailsPipeline_ || &out==&openbrushMagicDustPipeline_ ||
            &out==&openbrushChromaticWavePipeline_ || &out==&openbrushElectricityPipeline_) {
            blend.blendEnable=VK_TRUE;
            blend.srcColorBlendFactor=VK_BLEND_FACTOR_SRC_ALPHA;
            blend.dstColorBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
            blend.colorBlendOp=VK_BLEND_OP_ADD;
            blend.srcAlphaBlendFactor=VK_BLEND_FACTOR_ONE;
            blend.dstAlphaBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
            blend.alphaBlendOp=VK_BLEND_OP_ADD;
        }
        // Emissive fire: additive light accumulation, without depth writes.
        if (&out==&openbrushFirePipeline_ || &out==&openbrushSunPipeline_ || &out==&openbrushLightningPipeline_ ||
            &out==&openbrushNeonTrailsPipeline_ || &out==&openbrushMagicDustPipeline_ ||
            &out==&openbrushChromaticWavePipeline_ || &out==&openbrushElectricityPipeline_) {
            blend.blendEnable=VK_TRUE;
            blend.srcColorBlendFactor=VK_BLEND_FACTOR_SRC_ALPHA;
            blend.dstColorBlendFactor=VK_BLEND_FACTOR_ONE;
            blend.colorBlendOp=VK_BLEND_OP_ADD;
            blend.srcAlphaBlendFactor=VK_BLEND_FACTOR_ONE;
            blend.dstAlphaBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
            blend.alphaBlendOp=VK_BLEND_OP_ADD;
        }
        if (&out==&openbrushDotsPipeline_) {
            blend.blendEnable=VK_TRUE;
            blend.srcColorBlendFactor=VK_BLEND_FACTOR_ONE;
            blend.dstColorBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
            blend.colorBlendOp=VK_BLEND_OP_ADD;
            blend.srcAlphaBlendFactor=VK_BLEND_FACTOR_ONE;
            blend.dstAlphaBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
            blend.alphaBlendOp=VK_BLEND_OP_ADD;
        }
        if(procedural) {
            blend.blendEnable=VK_TRUE;
            blend.srcColorBlendFactor=VK_BLEND_FACTOR_SRC_ALPHA; blend.dstColorBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
            blend.srcAlphaBlendFactor=VK_BLEND_FACTOR_ONE; blend.dstAlphaBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
        }
        if(solidVoxen || &out==&openbrushChaosCityPipeline_) blend.blendEnable=VK_FALSE;
        if(&out==&meshDepthPipeline_) {
            blend.colorWriteMask=0;
            blend.blendEnable=VK_FALSE;
        }
        VkPipelineColorBlendStateCreateInfo cb{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};
        cb.attachmentCount=1; cb.pAttachments=&blend;
        VkDynamicState dyns[]={VK_DYNAMIC_STATE_VIEWPORT,VK_DYNAMIC_STATE_SCISSOR};
        VkPipelineDynamicStateCreateInfo dyn{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};
        dyn.dynamicStateCount=2; dyn.pDynamicStates=dyns;
    
        VkGraphicsPipelineCreateInfo pi{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};
        pi.stageCount=2; pi.pStages=stages; pi.pVertexInputState=&vi; pi.pInputAssemblyState=&ia;
        pi.pViewportState=&vp; pi.pRasterizationState=&rs; pi.pMultisampleState=&ms;
        pi.pColorBlendState=&cb; pi.pDepthStencilState=&ds; pi.pDynamicState=&dyn; pi.layout=pipelineLayout_;
#ifdef VOXEN_WITH_IMGUI
        if(&out==&imguiPanelPipeline_)pi.layout=imguiPanelPipelineLayout_;
#endif
#ifdef VOXEN_WITH_GLB_IMPORT
        if(&out==&glbTexturedPipeline_)pi.layout=glbTexturePipelineLayout_;
#endif
        if(&out==&openbrushDotsPipeline_)pi.layout=openbrushDotsPipelineLayout_;
        if(&out==&openbrushMeshPipeline_)pi.layout=openbrushMeshPipelineLayout_;
        if(&out==&openbrushSmokePipeline_ || &out==&openbrushFirePipeline_ || &out==&openbrushSnowPipeline_ || &out==&openbrushEmbersPipeline_ || &out==&openbrushBubblesPipeline_ ||
           &out==&openbrushLightningPipeline_ || &out==&openbrushNeonTrailsPipeline_ || &out==&openbrushMagicDustPipeline_ ||
           &out==&openbrushChromaticWavePipeline_ || &out==&openbrushElectricityPipeline_)pi.layout=openbrushSmokePipelineLayout_;
        if(&out==&panoramaPipeline_)pi.layout=panoramaPipelineLayout_;
        if(&out==&galleryCylinderPicturePipeline_ || &out==&surfacePicturePipeline_)
            pi.layout=galleryPicturePipelineLayout_;
        pi.renderPass=renderPass_;
        const auto result=vkCreateGraphicsPipelines(device_, VK_NULL_HANDLE, 1, &pi, nullptr, &out);
        vkDestroyShaderModule(device_, fs, nullptr);
        vkDestroyShaderModule(device_, vs, nullptr);
        checkVk(result,"vkCreateGraphicsPipelines");
    };
#ifdef VOXEN_WITH_GLB_IMPORT
    buildMaterialPipeline_=[buildPipeline](const std::vector<uint32_t>& words) {
        VkPipeline pipeline=VK_NULL_HANDLE;
        buildPipeline(glbTexturedVert,glbTexturedVertSize,reinterpret_cast<const uint8_t*>(words.data()),
                      words.size()*sizeof(uint32_t),pipeline,true);
        return pipeline;
    };
#endif
    buildPipeline(openbrushMeshVert,openbrushMeshVertSize,openbrushMeshFrag,openbrushMeshFragSize,openbrushMeshPipeline_);
    buildPipeline(openbrushSmokeVert,openbrushSmokeVertSize,openbrushSmokeFrag,openbrushSmokeFragSize,openbrushSmokePipeline_);
    buildPipeline(openbrushFireVert,openbrushFireVertSize,openbrushFireFrag,openbrushFireFragSize,openbrushFirePipeline_);
    buildPipeline(openbrushSunVert,openbrushSunVertSize,openbrushSunFrag,openbrushSunFragSize,openbrushSunPipeline_);
    buildPipeline(openbrushChaosCityVert,openbrushChaosCityVertSize,openbrushChaosCityFrag,openbrushChaosCityFragSize,openbrushChaosCityPipeline_);
    buildPipeline(openbrushSnowVert,openbrushSnowVertSize,openbrushSnowFrag,openbrushSnowFragSize,openbrushSnowPipeline_);
    buildPipeline(openbrushEmbersVert,openbrushEmbersVertSize,openbrushEmbersFrag,openbrushEmbersFragSize,openbrushEmbersPipeline_);
    buildPipeline(openbrushBubblesVert,openbrushBubblesVertSize,openbrushBubblesFrag,openbrushBubblesFragSize,openbrushBubblesPipeline_);
    buildPipeline(openbrushLightningVert,openbrushLightningVertSize,openbrushLightningFrag,openbrushLightningFragSize,openbrushLightningPipeline_);
    buildPipeline(openbrushNeonTrailsVert,openbrushNeonTrailsVertSize,openbrushNeonTrailsFrag,openbrushNeonTrailsFragSize,openbrushNeonTrailsPipeline_);
    buildPipeline(openbrushMagicDustVert,openbrushMagicDustVertSize,openbrushMagicDustFrag,openbrushMagicDustFragSize,openbrushMagicDustPipeline_);
    buildPipeline(openbrushChromaticWaveVert,openbrushChromaticWaveVertSize,openbrushChromaticWaveFrag,openbrushChromaticWaveFragSize,openbrushChromaticWavePipeline_);
    buildPipeline(openbrushElectricityVert,openbrushElectricityVertSize,openbrushElectricityFrag,openbrushElectricityFragSize,openbrushElectricityPipeline_);
    buildPipeline(openbrushDotsVert,openbrushDotsVertSize,openbrushDotsFrag,openbrushDotsFragSize,openbrushDotsPipeline_);
    buildPipeline(panoramaVert,panoramaVertSize,panoramaFrag,panoramaFragSize,panoramaPipeline_);
    buildPipeline(organicSphereVert, organicSphereVertSize, organicSphereFrag, organicSphereFragSize, organicSpherePipeline_);
    buildPipeline(torusKnotVert, torusKnotVertSize, organicSphereFrag, organicSphereFragSize, torusKnotPipeline_);
    buildPipeline(spikeBloomVert, spikeBloomVertSize, organicSphereFrag, organicSphereFragSize, spikeBloomPipeline_);
    buildPipeline(jellyfishVert, jellyfishVertSize, organicSphereFrag, organicSphereFragSize, jellyfishPipeline_);
    buildPipeline(tentacleCreatureVert, tentacleCreatureVertSize, tentacleCreatureFrag, tentacleCreatureFragSize, tentacleCreaturePipeline_);
    buildPipeline(earthwormVert, earthwormVertSize, organicSphereFrag, organicSphereFragSize, earthwormPipeline_);
    buildPipeline(cloudVert, cloudVertSize, cloudFrag, cloudFragSize, cloudPipeline_);
    buildPipeline(metaballsVert, metaballsVertSize, organicSphereFrag, organicSphereFragSize, metaballsPipeline_);
    buildPipeline(voxenFlatCubeVert, voxenFlatCubeVertSize, voxenPlasmaFrag, voxenPlasmaFragSize, voxenPlasmaPipeline_);
    buildPipeline(voxenFlatCubeVert, voxenFlatCubeVertSize, voxenSpheresFrag, voxenSpheresFragSize, voxenSpheresPipeline_);
    buildPipeline(voxenFlatCubeVert, voxenFlatCubeVertSize, voxenFractalPyramidFrag, voxenFractalPyramidFragSize, voxenFractalPyramidPipeline_);
    buildPipeline(voxenFlatCubeVert, voxenFlatCubeVertSize, voxenPhyllotaxisFrag, voxenPhyllotaxisFragSize, voxenPhyllotaxisPipeline_);
    buildPipeline(voxenFlatCubeVert, voxenFlatCubeVertSize, voxenStickmanEchoFrag, voxenStickmanEchoFragSize, voxenStickmanEchoPipeline_);
    buildPipeline(voxenFlatCubeVert, voxenFlatCubeVertSize, voxenCacodemonFrag, voxenCacodemonFragSize, voxenCacodemonPipeline_);
    buildPipeline(voxenFlatCubeVert, voxenFlatCubeVertSize, voxenGoldeenFrag, voxenGoldeenFragSize, voxenGoldeenPipeline_);
    buildPipeline(voxenFlatCubeVert, voxenFlatCubeVertSize, voxenPbrSmileFrag, voxenPbrSmileFragSize, voxenPbrSmilePipeline_);
    buildPipeline(voxenFlatCubeVert, voxenFlatCubeVertSize, voxenCubeCloudFrag, voxenCubeCloudFragSize, voxenCubeCloudPipeline_);
    buildPipeline(voxenFlatCubeVert, voxenFlatCubeVertSize, voxenRubikCubeFrag, voxenRubikCubeFragSize, voxenRubikCubePipeline_);
    buildPipeline(meshWireVert, meshWireVertSize, laserFrag, laserFragSize, voxenMandelbulbPipeline_);
    buildPipeline(mandelbulbLitVert, mandelbulbLitVertSize, mandelbulbLitFrag, mandelbulbLitFragSize, voxenMandelbulbLitPipeline_);
#ifdef VOXEN_WITH_GLB_IMPORT
    buildPipeline(mandelbulbLitVert,mandelbulbLitVertSize,mandelbulbLitFrag,mandelbulbLitFragSize,glbPipeline_);
    buildPipeline(glbOriginalVert,glbOriginalVertSize,glbOriginalFrag,glbOriginalFragSize,glbOriginalPipeline_);
    buildPipeline(glbTexturedVert,glbTexturedVertSize,glbTexturedFrag,glbTexturedFragSize,glbTexturedPipeline_);
#endif
    buildPipeline(voxenAttractorVert, voxenAttractorVertSize, voxenAttractorFrag, voxenAttractorFragSize, voxenAttractorPipeline_);
    buildPipeline(cubeVert, cubeVertSize, laserFrag, laserFragSize, laserPipeline_);
    buildPipeline(cubeVert, cubeVertSize, handOutlineFrag, handOutlineFragSize, handOutlinePipeline_);
    buildPipeline(fractalVert, fractalVertSize, liquidRoomFrag, liquidRoomFragSize, liquidRoomPipeline_);
    buildPipeline(fractalVert, fractalVertSize, solidWallFrag, solidWallFragSize, solidWallPipeline_);
    buildPipeline(meshWireVert, meshWireVertSize, meshWireFrag, meshWireFragSize, meshWirePipeline_);
    buildPipeline(meshDepthVert, meshDepthVertSize, meshDepthFrag, meshDepthFragSize, meshDepthPipeline_);
    buildPipeline(fractalVert, fractalVertSize, matrixRainFrag, matrixRainFragSize, matrixRainPipeline_);
    buildPipeline(fractalVert, fractalVertSize, chromaticEdgesFrag, chromaticEdgesFragSize, chromaticEdgesPipeline_);
    buildPipeline(fractalVert, fractalVertSize, cosmicPaletteFrag, cosmicPaletteFragSize, cosmicPalettePipeline_);
    buildPipeline(fractalVert, fractalVertSize, synthwaveSunsetFrag, synthwaveSunsetFragSize, synthwaveSunsetPipeline_);
    buildPipeline(fractalVert, fractalVertSize, oceanWavesFrag, oceanWavesFragSize, oceanWavesPipeline_);
    buildPipeline(fractalVert, fractalVertSize, universeWithinFrag, universeWithinFragSize, universeWithinPipeline_);
    buildPipeline(fractalVert, fractalVertSize, cyberCityFrag, cyberCityFragSize, cyberCityPipeline_);
    buildPipeline(fractalVert, fractalVertSize, voronoiFallFrag, voronoiFallFragSize, voronoiFallPipeline_);
    buildPipeline(fractalVert, fractalVertSize, tanGlitchFrag, tanGlitchFragSize, tanGlitchPipeline_);
    buildPipeline(fractalVert, fractalVertSize, heppGlowFrag, heppGlowFragSize, heppGlowPipeline_);
    buildPipeline(fractalVert, fractalVertSize, phiFieldFrag, phiFieldFragSize, phiFieldPipeline_);
    buildPipeline(fractalVert, fractalVertSize, soundDemoFrag, soundDemoFragSize, soundDemoPipeline_);
    buildPipeline(fractalVert, fractalVertSize, midnightRideFrag, midnightRideFragSize, midnightRidePipeline_);
    buildPipeline(fractalVert, fractalVertSize, rainbowSpiralFrag, rainbowSpiralFragSize, rainbowSpiralPipeline_);
    buildPipeline(fractalVert, fractalVertSize, mobiusSpiralFrag, mobiusSpiralFragSize, mobiusSpiralPipeline_);
    buildPipeline(fractalVert, fractalVertSize, thereminWaveFrag, thereminWaveFragSize, thereminWavePipeline_);
    buildPipeline(fractalVert, fractalVertSize, geometricKaleidoscopeFrag, geometricKaleidoscopeFragSize, geometricKaleidoscopePipeline_);
    buildPipeline(fractalVert, fractalVertSize, mandelbrotZoomFrag, mandelbrotZoomFragSize, mandelbrotZoomPipeline_);
    buildPipeline(fractalVert, fractalVertSize, carouselFrag, carouselFragSize, carouselPipeline_);
    buildPipeline(fractalVert, fractalVertSize, galleryPortalFrag, galleryPortalFragSize, galleryPortalPipeline_);
    buildPipeline(galleryCylinderVert, galleryCylinderVertSize, galleryCylinderFrag, galleryCylinderFragSize, galleryCylinderPipeline_);
    buildPipeline(galleryCylinderVert, galleryCylinderVertSize, galleryCylinderPictureFrag, galleryCylinderPictureFragSize, galleryCylinderPicturePipeline_);
    buildPipeline(fractalVert,fractalVertSize,surfacePictureFrag,surfacePictureFragSize,surfacePicturePipeline_);
    buildPipeline(fractalVert,fractalVertSize,surfacePreviewFrag,surfacePreviewFragSize,surfacePreviewPipeline_);
    buildPipeline(galleryCylinderVert, galleryCylinderVertSize, matrixRainFrag, matrixRainFragSize, galleryCylinderMatrixPipeline_);
    buildPipeline(galleryCylinderVert, galleryCylinderVertSize, oceanWavesFrag, oceanWavesFragSize, galleryCylinderOceanPipeline_);
    buildPipeline(galleryCylinderVert, galleryCylinderVertSize, liquidRoomFrag, liquidRoomFragSize, galleryCylinderLiquidPipeline_);
    buildPipeline(cubeVert, cubeVertSize, mechanicalCannonFrag, mechanicalCannonFragSize, mechanicalCannonPipeline_);
#ifdef VOXEN_WITH_IMGUI
    buildPipeline(fractalVert, fractalVertSize, imguiPanelFrag, imguiPanelFragSize, imguiPanelPipeline_);
#endif
}

void XrSwapchainRenderer::createFramebuffers() {
    VkPhysicalDeviceMemoryProperties memoryProperties{};
    vkGetPhysicalDeviceMemoryProperties(physicalDevice_, &memoryProperties);
    for (auto& eye : eyes_) {
        VkImageCreateInfo imageInfo{VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
        imageInfo.imageType = VK_IMAGE_TYPE_2D;
        imageInfo.format = depthFormat_;
        imageInfo.extent = {static_cast<uint32_t>(eye.width), static_cast<uint32_t>(eye.height), 1};
        imageInfo.mipLevels = 1;
        imageInfo.arrayLayers = 1;
        imageInfo.samples = VK_SAMPLE_COUNT_1_BIT;
        imageInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
        imageInfo.usage = VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT;
        imageInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        checkVk(vkCreateImage(device_, &imageInfo, nullptr, &eye.depthImage), "vkCreateImage(depth)");

        VkMemoryRequirements requirements{};
        vkGetImageMemoryRequirements(device_, eye.depthImage, &requirements);
        uint32_t memoryType = UINT32_MAX;
        for (uint32_t i = 0; i < memoryProperties.memoryTypeCount; ++i) {
            if ((requirements.memoryTypeBits & (1u << i)) &&
                (memoryProperties.memoryTypes[i].propertyFlags & VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT)) {
                memoryType = i;
                break;
            }
        }
        if (memoryType == UINT32_MAX) throw std::runtime_error("No device-local memory type for depth image");
        VkMemoryAllocateInfo allocation{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
        allocation.allocationSize = requirements.size;
        allocation.memoryTypeIndex = memoryType;
        checkVk(vkAllocateMemory(device_, &allocation, nullptr, &eye.depthMemory), "vkAllocateMemory(depth)");
        checkVk(vkBindImageMemory(device_, eye.depthImage, eye.depthMemory, 0), "vkBindImageMemory(depth)");

        VkImageViewCreateInfo depthViewInfo{VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
        depthViewInfo.image = eye.depthImage;
        depthViewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
        depthViewInfo.format = depthFormat_;
        depthViewInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;
        depthViewInfo.subresourceRange.levelCount = 1;
        depthViewInfo.subresourceRange.layerCount = 1;
        checkVk(vkCreateImageView(device_, &depthViewInfo, nullptr, &eye.depthView), "vkCreateImageView(depth)");

        eye.views.resize(eye.images.size());
        eye.framebuffers.resize(eye.images.size());
        for (std::size_t i = 0; i < eye.images.size(); ++i) {
            VkImageViewCreateInfo iv{VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
            iv.image = eye.images[i].image;
            iv.viewType = VK_IMAGE_VIEW_TYPE_2D;
            iv.format = colorFormat_;
            iv.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
            iv.subresourceRange.levelCount = 1;
            iv.subresourceRange.layerCount = 1;
            checkVk(vkCreateImageView(device_, &iv, nullptr, &eye.views[i]), "vkCreateImageView(color)");

            const VkImageView attachments[] = {eye.views[i], eye.depthView};
            VkFramebufferCreateInfo fb{VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO};
            fb.renderPass = renderPass_;
            fb.attachmentCount = 2;
            fb.pAttachments = attachments;
            fb.width = static_cast<uint32_t>(eye.width);
            fb.height = static_cast<uint32_t>(eye.height);
            fb.layers = 1;
            checkVk(vkCreateFramebuffer(device_, &fb, nullptr, &eye.framebuffers[i]), "vkCreateFramebuffer");
        }
    }
}

void XrSwapchainRenderer::updateControllerInteraction(
    const std::array<XrPosef, 2>& poses,
    const std::array<bool, 2>& tracked,
    const std::array<bool, 2>& pressed,
    const std::array<XrVector2f, 2>& thumbsticks) {
    controllerPoses_=poses;
    controllerTracked_=tracked;
#ifdef VOXEN_WITH_IMGUI
    uiTrigger_[0]=pressed[0];
    uiTrigger_[1]=pressed[1];
#endif
#ifdef VOXEN_WITH_IMGUI
    const bool galleryTriggerEdge=pressed[1] && !lastGalleryTriggerPressed_;
    lastGalleryTriggerPressed_=pressed[1];
    if(pendingGalleryFloorAction_==1 && tracked[1]) {
        // Forward/backward on right thumbstick adjusts the preview and final
        // portal distance; independent of controller pitch.
        const float axis=thumbsticks[1].y;
        if(std::fabs(axis)>0.18f)
            galleryPlacementDistance_=std::clamp(
                galleryPlacementDistance_+axis*0.035f,0.5f,5.0f);
    }
    if(pendingGalleryFloorAction_==1 && galleryTriggerEdge && tracked[1] && !imguiCarousel_.visible) {
        const auto& pose=poses[1];
        const auto& q=pose.orientation;
        const std::array<float,3> forward{
            -2.f*(q.x*q.z+q.w*q.y),
            -2.f*(q.y*q.z-q.w*q.x),
            -(1.f-2.f*(q.x*q.x+q.y*q.y))};
        voxen::gallery::Pose placed{};
        placed.positionMeters={
            pose.position.x+galleryPlacementDistance_*forward[0],
            pose.position.y+galleryPlacementDistance_*forward[1],
            pose.position.z+galleryPlacementDistance_*forward[2]};
        // Raycast vertically down at the placement location. A floor plane's
        // center is not necessarily its intersection at this X/Z position.
        const std::array<float,3> down{0.f,-1.f,0.f};
        const std::array<float,3> above{
            placed.positionMeters[0],pose.position.y+2.0f,placed.positionMeters[2]};
        const auto floor=voxen::gallery::intersectTrackedFloor(
            environmentSurfaces_.surfaces(),above,down);
        if(floor)placed.positionMeters[1]=floor->localPose.positionMeters[1];
        const bool valid=floor.has_value() && portalManager_ && portalManager_->localized() &&
            selectedSceneIndex_>=0 &&
            static_cast<std::size_t>(selectedSceneIndex_)<sceneIds_.size();
        const auto id=valid?portalManager_->placeAtPose(sceneIds_[selectedSceneIndex_],placed):
            std::optional<voxen::gallery::InstanceId>{};
        if(id) {
            selectedPortalId_=*id;
            pendingGalleryFloorAction_=0;
            imguiCarousel_.sceneStatus="Static Voxen placed";
        } else imguiCarousel_.sceneStatus=!floor
            ? "No tracked Meta floor at portal location; placement cancelled"
            : "Placement failed: room anchor or scene unavailable";
    }
#endif
#ifdef VOXEN_WITH_IMGUI
    // Gallery right-hand ray: trigger grabs a sphere, moving controller drags it,
    // releasing trigger persists the final pose relative to the Meta room anchor.
    if(!editingMode() && !immersiveSceneActive_ && pendingGalleryFloorAction_==0 &&
       portalManager_ && portalManager_->localized() && tracked[1]
#ifdef VOXEN_WITH_GLB_IMPORT
       && !glbPreview_
#endif
       ) {
        const auto& hand=poses[1];
        const auto& q=hand.orientation;
        const std::array<float,3> forward{
            -2.f*(q.x*q.z+q.w*q.y),
            -2.f*(q.y*q.z-q.w*q.x),
            -(1.f-2.f*(q.x*q.x+q.y*q.y))};
        if(galleryDragging_) {
            // Same right-stick distance control when moving an existing portal.
            // Preserve the portal's floor anchor; controller pitch must not lift it.
            const float axis=thumbsticks[1].y;
            if(std::fabs(axis)>0.18f)
                galleryGrabDistance_=std::clamp(galleryGrabDistance_+axis*0.035f,0.5f,5.f);
            galleryDraggedPose_.positionMeters[0]=hand.position.x+galleryGrabDistance_*forward[0];
            galleryDraggedPose_.positionMeters[2]=hand.position.z+galleryGrabDistance_*forward[2];
            const std::array<float,3> above{
                galleryDraggedPose_.positionMeters[0],hand.position.y+2.f,
                galleryDraggedPose_.positionMeters[2]};
            const auto floor=voxen::gallery::intersectTrackedFloor(
                environmentSurfaces_.surfaces(),above,{0.f,-1.f,0.f});
            galleryDragFloorValid_=floor.has_value();
            if(floor)galleryDraggedPose_.positionMeters[1]=floor->localPose.positionMeters[1];
            if(!pressed[1]) {
                // Always resolve the floor again at release. Never persist a
                // stale Y value or an X/Z location outside the tracked floor.
                const std::array<float,3> releaseAbove{
                    galleryDraggedPose_.positionMeters[0],hand.position.y+2.f,
                    galleryDraggedPose_.positionMeters[2]};
                const auto releaseFloor=voxen::gallery::intersectTrackedFloor(
                    environmentSurfaces_.surfaces(),releaseAbove,{0.f,-1.f,0.f});
                const bool validFloor=releaseFloor.has_value();
                if(validFloor)
                    galleryDraggedPose_.positionMeters[1]=releaseFloor->localPose.positionMeters[1];
                const bool saved=validFloor && selectedPortalId_ &&
                    portalManager_->moveToPose(*selectedPortalId_,galleryDraggedPose_);
                if(!saved)galleryDraggedPose_=galleryDragOriginalPose_;
                galleryDragFloorValid_=false;
                galleryDragging_=false;
                imguiCarousel_.sceneStatus=saved?"Portal snapped to Meta floor and saved":
                    "No tracked floor at release; portal position unchanged";
            }
        } else {
            galleryHoveredId_.reset();
            float nearest=10.f;
            for(const auto& portal:portalManager_->visible()) {
                const auto& p=portal.localPose.positionMeters;
                // Ray / finite vertical cylinder intersection. Using the
                // distance to the floor anchor fails for rays aimed at its top.
                const float scale=std::clamp(portal.scale,0.1f,4.f);
                const float radius=0.4f*scale;
                const float ox=hand.position.x-p[0], oz=hand.position.z-p[2];
                const float dx=forward[0], dz=forward[2];
                const float aa=dx*dx+dz*dz;
                if(aa<1e-6f)continue;
                const float bb=2.f*(ox*dx+oz*dz);
                const float cc=ox*ox+oz*oz-radius*radius;
                const float discriminant=bb*bb-4.f*aa*cc;
                if(discriminant<0.f)continue;
                const float root=std::sqrt(discriminant);
                const float t0=(-bb-root)/(2.f*aa);
                const float t1=(-bb+root)/(2.f*aa);
                const float t=t0>0.08f?t0:t1;
                if(t<0.08f || t>=nearest)continue;
                const float hitY=hand.position.y+t*forward[1];
                if(hitY>=p[1]-0.05f && hitY<=p[1]+1.6f*scale+0.05f) {
                    nearest=t;
                    galleryHoveredId_=portal.id;
                }
            }
            if(galleryTriggerEdge && galleryHoveredId_) {
                selectedPortalId_=galleryHoveredId_;
                // Keep the panel selection synchronized with ray selection;
                // otherwise the next UI update silently selects the old portal.
                for(std::size_t i=0;i<sceneIds_.size();++i) {
                    const auto portals=portalManager_->visible();
                    const auto it=std::find_if(portals.begin(),portals.end(),
                        [&](const voxen::gallery::VisiblePortal& p){return p.id==*selectedPortalId_;});
                    if(it!=portals.end() && it->sceneId==sceneIds_[i]) {
                        selectedSceneIndex_=static_cast<int>(i);
                        imguiCarousel_.selectedScene=static_cast<int>(i);
                        break;
                    }
                }
                // Grab by the column's center (half height), not the ray
                // intersection on its surface. The stored pose remains floor-based.
                for(const auto& portal:portalManager_->visible())
                    if(portal.id==*selectedPortalId_) {
                        galleryDraggedPose_=portal.localPose;
                        galleryDragOriginalPose_=portal.localPose;
                        galleryDragFloorValid_=true;
                        const auto& base=portal.localPose.positionMeters;
                        const float halfHeight=0.8f*std::clamp(portal.scale,0.1f,4.f);
                        const float cx=base[0]-hand.position.x;
                        const float cy=base[1]+halfHeight-hand.position.y;
                        const float cz=base[2]-hand.position.z;
                        galleryGrabDistance_=std::clamp(
                            cx*forward[0]+cy*forward[1]+cz*forward[2],0.5f,5.f);
                        break;
                    }
                galleryDragging_=true;
                galleryDeleteArmedUntil_={};
                imguiCarousel_.sceneStatus="Moving sphere; release trigger to save, B twice to delete";
            }
        }
    } else if(galleryDragging_ && !pressed[1]) {
        galleryDragging_=false;
    }
#endif
    if(tracked[0]) {
        float axis=thumbsticks[0].x;
        if(std::fabs(axis)<0.3f)nativeMenuStickLatched_=false;
        if(!nativeMenuStickLatched_ && std::fabs(axis)>0.70f){
            nativeMenuPage_=(nativeMenuPage_+(axis>0?1:3))%4;
            nativeMenuStickLatched_=true;
        }
    }
#ifdef VOXEN_WITH_IMGUI
#ifdef VOXEN_WITH_GLB_IMPORT
    if(glbPreview_ && tracked[1]) {
        const auto& pose=poses[1];
        const auto& q=pose.orientation;
        const std::array<float,3> forward{
            -2.f*(q.x*q.z+q.w*q.y),
            -2.f*(q.y*q.z-q.w*q.x),
            -(1.f-2.f*(q.x*q.x+q.y*q.y))};
        glbPlacement_={pose.position.x+0.38f*forward[0],
                       pose.position.y+0.38f*forward[1],
                       pose.position.z+0.38f*forward[2]};
        const float x=thumbsticks[1].x;
        if(std::fabs(x)<0.3f)glbStickLatched_=false;
        if(!glbStickLatched_ && std::fabs(x)>0.72f) {
            glbScale_=std::clamp(glbScale_*(x>0.f?1.2f:1.f/1.2f),0.01f,2.f);
            glbStickLatched_=true;
        }
        if(galleryTriggerEdge && !panelAimed_) {
            glbPreview_=false;
            glbPlaced_=true;
            glbInGallery_=!editingMode() && !immersiveSceneActive_;
#ifdef VOXEN_WITH_IMGUI
            imguiCarousel_.glbStatus="GLB placed; select a file to preview again";
#endif
        }
    } else glbStickLatched_=false;
#endif
    // In editing mode the right stick continuously adjusts size (X)
    // and placement distance (Y); menu selection is handled by the carousel.
    if(editingMode() && !immersiveSceneActive_) {
        const float x=thumbsticks[1].x;
        const float y=thumbsticks[1].y;
        // Per-frame exponential scaling is smooth and reversible; deadzone
        // avoids drift, while a logarithmic step spans the full 10x range.
        const float sizeAxis=std::fabs(x)>0.18f ?
            std::copysign((std::fabs(x)-0.18f)/0.82f,x) : 0.f;
        if(sizeAxis!=0.f && imguiCarousel_.mediaPlacementEnabled)
            imguiCarousel_.mediaPreviewScale=std::clamp(
                imguiCarousel_.mediaPreviewScale*std::exp(sizeAxis*0.025f),0.1f,10.f);
        if(sizeAxis!=0.f && !imguiCarousel_.mediaPlacementEnabled)
            imguiCarousel_.voxenScale=std::clamp(
            imguiCarousel_.voxenScale*std::exp(sizeAxis*0.025f),0.18f,
            imguiCarousel_.particlePaintEnabled?6.f:0.60f);
        const float distanceAxis=std::fabs(y)>0.18f ?
            std::copysign((std::fabs(y)-0.18f)/0.82f,y) : 0.f;
        editorPlacementDistance_=std::clamp(editorPlacementDistance_+
            distanceAxis*0.035f,0.15f,8.f);
        imguiCarousel_.placementDistance=editorPlacementDistance_;
    } else {
        editorPresetStickLatched_=false;
        editorScaleStickLatched_=false;
    }
    // A selected media is a live quad preview. The trigger is used once to
    // place it; no trigger hold is needed to move or resize the preview.
    if(editingMode() && !immersiveSceneActive_ &&
       imguiCarousel_.mediaPlacementEnabled && tracked[1]) {
        auto& drag=imguiCarousel_.mediaDrag;
        const auto& pose=poses[1];
        const auto& q=pose.orientation;
        const std::array<float,3> dir{
            -2.f*(q.x*q.z+q.w*q.y),
            -2.f*(q.y*q.z-q.w*q.x),
            -(1.f-2.f*(q.x*q.x+q.y*q.y))};
        const std::array<float,3> origin{pose.position.x,pose.position.y,pose.position.z};
        std::optional<voxen::ui::SurfaceMediaHit> nearest;
        for(const auto& surface:environmentSurfaces_.surfaces()) {
            auto hit=voxen::ui::hitMediaSurface(surface,origin,dir);
            if(hit && (!nearest || hit->depth<nearest->depth))nearest=std::move(hit);
        }
        if(!drag.active)
            drag.begin({imguiCarousel_.mediaToolKind,imguiCarousel_.mediaToolFilename,
                imguiCarousel_.mediaToolShaderMode},editorPlacementDistance_);
        drag.update(editorPlacementDistance_,nearest);
        imguiCarousel_.mediaPreviewSurface=drag.snapped?
            static_cast<std::int64_t>(drag.snapped->id):-1;
        if(galleryTriggerEdge && !panelAimed_ && pendingGalleryFloorAction_==0) {
            bool placed=false;
            if(drag.snapped) {
                const auto uuid=drag.snapped->uuid;
                placed=drag.finish(imguiCarousel_.mediaEditor);
                if(placed)imguiCarousel_.selectedSurfaceUuid=uuid;
            } else if(freeMedia_.size()<256) {
                voxen::gallery::SavedFreeMedia quad;
                quad.kind=imguiCarousel_.mediaToolKind;
                quad.filename=imguiCarousel_.mediaToolFilename;
                quad.shaderMode=imguiCarousel_.mediaToolShaderMode;
                quad.center={origin[0]+dir[0]*drag.visibleDistance,
                    origin[1]+dir[1]*drag.visibleDistance,
                    origin[2]+dir[2]*drag.visibleDistance};
                quad.orientation={q.x,q.y,q.z,q.w};
                const float halfSize=.14f*imguiCarousel_.mediaPreviewScale;
                quad.halfExtents={halfSize,halfSize};
                quad.motionMode=std::clamp(imguiCarousel_.motionMode,0,4);
                quad.motionSpeed=std::clamp(imguiCarousel_.particleMotionSpeed,.1f,4.f);
                freeMedia_.push_back(std::move(quad));
                imguiCarousel_.selectedFreeMedia=static_cast<int>(freeMedia_.size()-1);
                imguiCarousel_.selectedFreeMotion=freeMedia_.back().motionMode;
                imguiCarousel_.selectedFreeSpeed=freeMedia_.back().motionSpeed;
                placed=true;
            }
            drag.cancel();
            imguiCarousel_.mediaPlacementEnabled=false;
            imguiCarousel_.mediaDragPending=false;
            imguiCarousel_.mediaPreviewSurface=-1;
            imguiCarousel_.applyMediaStatus=placed?
                "Media placed (B to delete when aimed)":"Placement failed";
        }
    } else {
        imguiCarousel_.mediaDrag.cancel();
        imguiCarousel_.mediaPreviewSurface=-1;
    }
    // Existing free-media quads are movable by pointing and holding trigger.
    // This shares the controller ray with gallery picking but is editor-only.
    if(editingMode() && !immersiveSceneActive_ && tracked[1] &&
       !imguiCarousel_.mediaPlacementEnabled) {
        const auto& pose=poses[1];
        const auto& q=pose.orientation;
        const std::array<float,3> dir{
            -2.f*(q.x*q.z+q.w*q.y),-2.f*(q.y*q.z-q.w*q.x),
            -(1.f-2.f*(q.x*q.x+q.y*q.y))};
        const std::array<float,3> origin{pose.position.x,pose.position.y,pose.position.z};
        if(galleryTriggerEdge && !panelAimed_) {
            float nearest=8.1f;
            draggedFreeMedia_.reset();
            for(std::size_t i=0;i<freeMedia_.size();++i) {
                auto pickPlane=freeMediaPlane(freeMedia_[i]);
            // Small previews remain pickable without enlarging their render quad.
            pickPlane.halfExtents[0]=std::max(pickPlane.halfExtents[0],.065f);
            pickPlane.halfExtents[1]=std::max(pickPlane.halfExtents[1],.065f);
            const auto hit=voxen::ui::hitMediaSurface(pickPlane,origin,dir);
                if(hit && hit->depth<nearest) {
                    nearest=hit->depth;
                    draggedFreeMedia_=i;
                }
            }
            if(draggedFreeMedia_) {
                grabbedFreeMediaDepth_=nearest;
                imguiCarousel_.selectedFreeMedia=static_cast<int>(*draggedFreeMedia_);
                imguiCarousel_.selectedFreeMotion=freeMedia_[*draggedFreeMedia_].motionMode;
                imguiCarousel_.selectedFreeSpeed=freeMedia_[*draggedFreeMedia_].motionSpeed;
            }
        }
        if(draggedFreeMedia_ && *draggedFreeMedia_<freeMedia_.size() && pressed[1]) {
            auto& item=freeMedia_[*draggedFreeMedia_];
            item.center={origin[0]+dir[0]*grabbedFreeMediaDepth_,
                origin[1]+dir[1]*grabbedFreeMediaDepth_,
                origin[2]+dir[2]*grabbedFreeMediaDepth_};
            item.orientation={q.x,q.y,q.z,q.w};
        }
    }
    if(!pressed[1])draggedFreeMedia_.reset();
    if(imguiCarousel_.applyFreeProperties) {
        imguiCarousel_.applyFreeProperties=false;
        const int index=imguiCarousel_.selectedFreeMedia;
        if(index>=0 && static_cast<std::size_t>(index)<freeMedia_.size()) {
            freeMedia_[index].motionMode=std::clamp(imguiCarousel_.selectedFreeMotion,0,4);
            freeMedia_[index].motionSpeed=std::clamp(imguiCarousel_.selectedFreeSpeed,.1f,4.f);
        }
    }
    // A single trigger click places exactly one instance. Never place when
    // aiming at the carousel, or during gallery/immersive interactions.
    if(tracked[1] && (galleryTriggerEdge ||
       (pressed[1] && imguiCarousel_.particlePaintEnabled)) && pendingGalleryFloorAction_==0 &&
       editingMode() && !immersiveSceneActive_ &&
       imguiCarousel_.voxenPaintEnabled && !imguiCarousel_.mediaPlacementEnabled &&
       !draggedFreeMedia_ && !panelAimed_
#ifdef VOXEN_WITH_GLB_IMPORT
       && !glbPreview_
#endif
       ) {
        const auto& pose=poses[1];
        const auto& q=pose.orientation;
        const std::array<float,3> dir{
            -2.f*(q.x*q.z+q.w*q.y),
            -2.f*(q.y*q.z-q.w*q.x),
            -(1.f-2.f*(q.x*q.x+q.y*q.y))};
        PlasmaVoxen v;
        const bool smoke=imguiCarousel_.particlePaintEnabled;
        const bool stars=smoke && imguiCarousel_.particlePreset==1;
        const bool fire=smoke && imguiCarousel_.particlePreset==2;
        const bool sun=smoke && imguiCarousel_.particlePreset==11;
        const bool chaosCity=smoke && imguiCarousel_.particlePreset==12;
        const bool snow=smoke && imguiCarousel_.particlePreset==3;
        const bool embers=smoke && imguiCarousel_.particlePreset==4;
        const bool bubbles=smoke && imguiCarousel_.particlePreset==5;
        const bool lightning=smoke && imguiCarousel_.particlePreset==6;
        const bool neon=smoke && imguiCarousel_.particlePreset==7;
        const bool dust=smoke && imguiCarousel_.particlePreset==8;
        const bool chromatic=smoke && imguiCarousel_.particlePreset==9;
        const bool electricity=smoke && imguiCarousel_.particlePreset==10;
        // Normal Voxens remain one-per-trigger. Smoke samples a continuous
        // controller trajectory and uses the same saved-runtime point fields.
        v.preset=!smoke ? imguiCarousel_.voxenPreset :
            electricity ? voxen::render::openbrush::ElectricityStrokePreset :
            chromatic ? voxen::render::openbrush::ChromaticWaveStrokePreset :
            dust ? voxen::render::openbrush::MagicDustStrokePreset :
            neon ? voxen::render::openbrush::NeonTrailsStrokePreset :
            lightning ? voxen::render::openbrush::LightningStrokePreset :
            bubbles ? voxen::render::openbrush::BubblesStrokePreset :
            embers ? voxen::render::openbrush::EmbersStrokePreset :
            snow ? voxen::render::openbrush::SnowStrokePreset :
            fire ? voxen::render::openbrush::FireStrokePreset :
            sun ? voxen::render::openbrush::SunStrokePreset :
            chaosCity ? voxen::render::openbrush::ChaosCityStrokePreset :
            stars ? voxen::render::openbrush::StarsStrokePreset :
                    voxen::render::openbrush::SmokeStrokePreset;
        v.flatVolume=imguiCarousel_.flatVoxenVolume;
        v.position={pose.position.x+editorPlacementDistance_*dir[0],
                    pose.position.y+editorPlacementDistance_*dir[1],
                    pose.position.z+editorPlacementDistance_*dir[2]};
        v.scale=std::clamp(imguiCarousel_.voxenScale,0.18f,smoke?6.f:0.60f);
        v.hue=smoke ? imguiCarousel_.smokeRgb[0] : imguiCarousel_.voxenHue;
        v.density=smoke ? imguiCarousel_.smokeRgb[1] : imguiCarousel_.voxenDensity;
        v.material=v.preset>=4 ? std::clamp(imguiCarousel_.voxenMaterial,0,11) :
            std::clamp(imguiCarousel_.mandelbulbMaterial,0,2);
        v.speed=smoke ? imguiCarousel_.smokeRgb[2] : imguiCarousel_.voxenSpeed;
        if(smoke){
            if(!smokeTriggerActive_)++nextBrushStrokeId_;
            v.strokeId=nextBrushStrokeId_;
            v.brushMotion=imguiCarousel_.particleMotionMode;
            v.brushMotionSpeed=imguiCarousel_.particleMotionSpeed;
            v.brushColorMode=imguiCarousel_.brushColorMode;
            v.brushColorCycle=imguiCarousel_.particleColorCycle;
            v.brushEndRgb={imguiCarousel_.brushEndRgb[0],
                imguiCarousel_.brushEndRgb[1],imguiCarousel_.brushEndRgb[2]};
        }
        v.motionEnabled=!smoke && imguiCarousel_.motionEnabled;
        v.velocity={dir[0]*imguiCarousel_.motionSpeed,
                    dir[1]*imguiCarousel_.motionSpeed,
                    dir[2]*imguiCarousel_.motionSpeed};
        bool accept=true;
        if(smoke) {
            voxen::render::openbrush::SmokeStrokePoint next{v.position,v.scale,0.f,1.f,{v.hue,v.density,v.speed}};
            // Each stroke starts with one point; thereafter distance sampling
            // is independent of controller frame rate.
            if(smokeTriggerActive_) {
                for(auto it=voxens_.rbegin();it!=voxens_.rend();++it) {
                    if(it->preset!=v.preset)continue;
                    accept=voxen::render::openbrush::shouldSampleSmoke(
                        {it->position,it->scale,0.f,1.f,{it->hue,it->density,it->speed}},next);
                    break;
                }
            }
        }
        if(accept && voxens_.size()<4096) {
            if(!smoke || !smokeTriggerActive_)placementHistory_.push_back(voxens_.size());
            voxens_.push_back(v);
            if(smoke)smokePaintDirty_=true;
#ifdef __ANDROID__
            __android_log_print(ANDROID_LOG_INFO,"Voxen",
                "Editor placed preset=%d scale=%.2f total=%zu",
                v.preset,v.scale,voxens_.size());
#endif
        }
    }
    smokeTriggerActive_=tracked[1] && pressed[1] && imguiCarousel_.particlePaintEnabled &&
        editingMode() && !immersiveSceneActive_ && !panelAimed_;
#endif
}

void XrSwapchainRenderer::undoLastPlacement() {
#ifdef VOXEN_WITH_IMGUI
    if(!editingMode() || immersiveSceneActive_)return;
    if(imguiCarousel_.page==1) {
        if(imguiCarousel_.mediaEditor.undo())
            imguiCarousel_.applyMediaStatus="Surface modification undone";
        return;
    }
    if(placementHistory_.empty())return;
    const auto start=placementHistory_.back();
    placementHistory_.pop_back();
    if(start>=voxens_.size())return;
    voxens_.erase(voxens_.begin()+static_cast<std::ptrdiff_t>(start),voxens_.end());
    smokeTriggerActive_=false;
    smokePaintDirty_=true;
    lastVoxenValid_=false;
    imguiCarousel_.voxenCount=static_cast<int>(voxens_.size());
#endif
}

namespace {
using PerfClock = std::chrono::steady_clock;
float perfMs(PerfClock::time_point start) {
    return std::chrono::duration<float,std::milli>(PerfClock::now()-start).count();
}
struct FramePerf {
    float brushBuild=0, brushUpload=0, fence=0, record=0, xrSwap=0, save=0;
};
thread_local FramePerf framePerf;
}
void XrSwapchainRenderer::rebuildSmokePaintGpu() {
    if(device_==VK_NULL_HANDLE || !smokePaintDirty_)return;
    const auto brushStart=PerfClock::now();
    using namespace voxen::render::openbrush;
    // Build each trigger-held stroke separately: geometry, gradient and motion
    // are immutable once placed. Legacy v8 points (strokeId=0) are grouped by
    // consecutive brush type to preserve existing saved scenes.
    struct StrokeGroup {
        int kind=0;
        std::uint32_t id=0;
        PlasmaVoxen settings;
        std::vector<SmokeStrokePoint> points;
    };
    std::vector<StrokeGroup> groups;
    groups.reserve(std::min<std::size_t>(voxens_.size(),128));
    for(const auto& v:voxens_) {
        const int kind=v.preset-27;
        if(kind<0 || kind>=13)continue;
        if(groups.empty() || groups.back().kind!=kind ||
           (v.strokeId!=0 && groups.back().id!=v.strokeId) ||
           (v.strokeId==0 && groups.back().id!=0)) {
            groups.push_back({kind,v.strokeId,v,{}});
        }
        groups.back().points.push_back(
            {v.position,v.scale,0.f,1.f,{v.hue,v.density,v.speed}});
    }
    // Exact input keys, including runtime draw metadata, prevent stale geometry
    // after undo, scene restore, deletion or brush property changes.
    struct CachedStroke {
        std::vector<float> key;
        CompiledScene scene;
    };
    static thread_local std::vector<CachedStroke> cache;
    std::vector<CachedStroke> nextCache;
    nextCache.reserve(groups.size());
    CompiledScene combined;
    combined.formatVersion=2;
    bool hasSmoke=false;
    for(auto& group:groups) {
        const auto n=group.points.size();
        const auto& settings=group.settings;
        hasSmoke=hasSmoke || group.kind==0;
        std::vector<float> key;
        key.reserve(9+n*9);
        key.insert(key.end(),{float(group.kind),float(settings.brushColorMode),
            float(settings.brushMotion),settings.brushMotionSpeed,settings.brushColorCycle});
        key.insert(key.end(),settings.brushEndRgb.begin(),settings.brushEndRgb.end());
        for(const auto& p:group.points) {
            key.insert(key.end(),p.center.begin(),p.center.end());
            key.insert(key.end(),{p.size,p.rotation,p.opacity});
            key.insert(key.end(),p.rgb.begin(),p.rgb.end());
        }
        const auto index=nextCache.size();
        if(index<cache.size() && cache[index].key==key) {
            nextCache.push_back(std::move(cache[index]));
            const auto& meshes=nextCache.back().scene.meshes;
            combined.meshes.insert(combined.meshes.end(),meshes.begin(),meshes.end());
            continue;
        }
        if(settings.brushColorMode==4 && n>1) {
            // Color is interpolated along the stroke, not with wall-clock time.
            const auto startRgb=group.points.front().rgb;
            for(std::size_t i=0;i<n;++i) {
                const float t=static_cast<float>(i)/static_cast<float>(n-1);
                for(int c=0;c<3;++c)
                    group.points[i].rgb[c]=startRgb[c]*(1.f-t)+settings.brushEndRgb[c]*t;
            }
        }
        CompiledScene scene;
        switch(group.kind) {
        case 0: scene=makeSmokeStrokeScene(group.points);hasSmoke=true;break;
        case 1: scene=makeStarsStrokeScene(group.points);break;
        case 2: scene=makeFireStrokeScene(group.points);break;
        case 11: scene=makeSunStrokeScene(group.points);break;
        case 12: scene=makeChaosCityStrokeScene(group.points);break;
        case 3: scene=makeSnowStrokeScene(group.points);break;
        case 4: scene=makeEmbersStrokeScene(group.points);break;
        case 5: scene=makeBubblesStrokeScene(group.points);break;
        case 6: scene=makeLightningStrokeScene(group.points);break;
        case 7: scene=makeNeonTrailsStrokeScene(group.points);break;
        case 8: scene=makeMagicDustStrokeScene(group.points);break;
        case 9: scene=makeChromaticWaveStrokeScene(group.points);break;
        case 10: scene=makeElectricityStrokeScene(group.points);break;
        default: break;
        }
        std::array<float,3> center{};
        for(const auto& p:group.points)
            for(int k=0;k<3;++k)center[k]+=p.center[k];
        for(float& c:center)c/=static_cast<float>(n);
        for(auto& mesh:scene.meshes) {
            mesh.motionMode=settings.brushMotion;
            mesh.motionSpeed=settings.brushMotionSpeed;
            mesh.colorCycle=settings.brushColorCycle;
            mesh.motionCenter=center;
        }
        combined.meshes.insert(combined.meshes.end(),scene.meshes.begin(),scene.meshes.end());
        nextCache.push_back({std::move(key),std::move(scene)});
    }
    cache=std::move(nextCache);
    const auto packed=packMeshes(combined);
    // renderImage() waits on fence_ after every vkQueueSubmit, for each eye.
    // Thus no submission referencing nativeParticleGpu_ is outstanding here:
    // replacing its allocation needs no device-wide stall. Keep this invariant
    // if renderImage is ever changed to allow multiple in-flight frames.
    framePerf.brushBuild+=perfMs(brushStart);
    const auto uploadStart=PerfClock::now();
    nativeParticleGpu_.destroy(device_);
    nativeParticleGpu_.upload(device_,physicalDevice_,packed);
    framePerf.brushUpload+=perfMs(uploadStart);
#ifdef VOXEN_WITH_GLB_IMPORT
    if(hasSmoke) {
#ifdef __ANDROID__
        const std::filesystem::path root="/sdcard/Android/data/org.voxen.xr/files";
#else
        const std::filesystem::path root=".";
#endif
        loadOpenBrushSmokeTexture(root/"tilts"/
            "Smoke-70d79cca-b159-4f35-990c-f02193947fe8-MainTex.png");
    }
#endif
    smokePaintDirty_=false;
}

void XrSwapchainRenderer::renderImage(EyeSwapchain& eye, uint32_t imageIndex, const XrView& xrView) {
    rebuildSmokePaintGpu();
    const auto recordStart=PerfClock::now();
    checkVk(vkResetFences(device_, 1, &fence_), "vkResetFences");
    checkVk(vkResetCommandBuffer(commandBuffer_, 0), "vkResetCommandBuffer");
    VkCommandBufferBeginInfo begin{VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};
    begin.flags=VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    checkVk(vkBeginCommandBuffer(commandBuffer_, &begin), "vkBeginCommandBuffer");

    if (gpuTimestampPool_ != VK_NULL_HANDLE) {
        vkCmdResetQueryPool(commandBuffer_, gpuTimestampPool_, 0, 2);
        vkCmdWriteTimestamp(commandBuffer_, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, gpuTimestampPool_, 0);
    }

#ifdef VOXEN_WITH_IMGUI
    if (imguiSurface_.ready() && ImGui::GetDrawData()!=nullptr && &eye==&eyes_[0])
        imguiSurface_.render(commandBuffer_,ImGui::GetDrawData());
#endif
    auto& layout=eye.layouts.at(imageIndex);
    if (layout != VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL) {
        VkImageMemoryBarrier barrier{VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER};
        barrier.oldLayout=layout; barrier.newLayout=VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
        barrier.srcQueueFamilyIndex=VK_QUEUE_FAMILY_IGNORED; barrier.dstQueueFamilyIndex=VK_QUEUE_FAMILY_IGNORED;
        barrier.image=eye.images.at(imageIndex).image;
        barrier.subresourceRange.aspectMask=VK_IMAGE_ASPECT_COLOR_BIT; barrier.subresourceRange.levelCount=1; barrier.subresourceRange.layerCount=1;
        barrier.dstAccessMask=VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
        vkCmdPipelineBarrier(commandBuffer_, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT,
                             0,0,nullptr,0,nullptr,1,&barrier);
        layout=VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    }

    VkClearValue clear{};
#ifdef VOXEN_WITH_IMGUI
    if(imguiCarousel_.panoramaSelected>=0) {
        clear.color.float32[0]=1.f;clear.color.float32[1]=1.f;
        clear.color.float32[2]=1.f;clear.color.float32[3]=1.f;
    } else
#endif
    if(mechanicalCannonPreview_) {
        clear.color.float32[0]=0.0F; clear.color.float32[1]=0.0F;
        clear.color.float32[2]=0.0F; clear.color.float32[3]=1.0F;
    } else {
        clear.color.float32[0]=0.08F; clear.color.float32[1]=0.12F;
        clear.color.float32[2]=0.22F; clear.color.float32[3]=0.0F;
    }
    VkRenderPassBeginInfo rbi{VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO};
    rbi.renderPass=renderPass_; rbi.framebuffer=eye.framebuffers.at(imageIndex);
    rbi.renderArea.extent={static_cast<uint32_t>(eye.width),static_cast<uint32_t>(eye.height)};
    VkClearValue clears[2]{};
    clears[0] = clear;
    clears[1].depthStencil = {1.0F, 0};
    rbi.clearValueCount=2; rbi.pClearValues=clears;
    vkCmdBeginRenderPass(commandBuffer_, &rbi, VK_SUBPASS_CONTENTS_INLINE);

    // OpenXR projection uses Y-up; Vulkan's positive-height viewport flips it.
    // Use a negative viewport height to retain the OpenXR world-space orientation.
    VkViewport viewport{0,static_cast<float>(eye.height),static_cast<float>(eye.width),-static_cast<float>(eye.height),0,1};
    VkRect2D scissor{{0,0},{static_cast<uint32_t>(eye.width),static_cast<uint32_t>(eye.height)}};
    vkCmdSetViewport(commandBuffer_,0,1,&viewport); vkCmdSetScissor(commandBuffer_,0,1,&scissor);

#if defined(VOXEN_WITH_GLB_IMPORT) && defined(VOXEN_WITH_IMGUI)
    // Opaque background first, with no depth writes. Real scene objects draw over it.
    if(imguiCarousel_.panoramaSelected>=0 && panoramaTexture_.descriptor && panoramaPipeline_) {
        struct PanoramaPush {
            float orientation[4];
            float tangents[4];
            float controls[4];
        } pc{};
        const auto& q=xrView.pose.orientation;
        pc.orientation[0]=q.x;pc.orientation[1]=q.y;
        pc.orientation[2]=q.z;pc.orientation[3]=q.w;
        pc.tangents[0]=std::tan(xrView.fov.angleLeft);
        pc.tangents[1]=std::tan(xrView.fov.angleRight);
        pc.tangents[2]=std::tan(xrView.fov.angleDown);
        pc.tangents[3]=std::tan(xrView.fov.angleUp);
        constexpr float radians=3.14159265358979323846f/180.f;
        pc.controls[0]=imguiCarousel_.panoramaYawDegrees*radians;
        pc.controls[1]=imguiCarousel_.panoramaHorizontalDegrees*radians;
        pc.controls[2]=imguiCarousel_.panoramaVerticalDegrees*radians;
        pc.controls[3]=panoramaFadeActive_
            ? std::clamp(std::chrono::duration<float>(
                std::chrono::steady_clock::now()-panoramaFadeStart_).count()/1.5f,0.f,1.f)
            : 1.f;
        vkCmdBindPipeline(commandBuffer_,VK_PIPELINE_BIND_POINT_GRAPHICS,panoramaPipeline_);
        if(panoramaPreviousTexture_.descriptor && panoramaFadeActive_) {
            // Draw the outgoing image fully opaque, then blend the incoming
            // image over it using smoothstep(progress). No white flash.
            const float incomingAlpha=pc.controls[3];
            pc.controls[3]=1.f;
            vkCmdBindDescriptorSets(commandBuffer_,VK_PIPELINE_BIND_POINT_GRAPHICS,
                panoramaPipelineLayout_,0,1,&panoramaPreviousTexture_.descriptor,0,nullptr);
            vkCmdPushConstants(commandBuffer_,panoramaPipelineLayout_,
                VK_SHADER_STAGE_FRAGMENT_BIT,0,sizeof(pc),&pc);
            vkCmdDraw(commandBuffer_,3,1,0,0);
            pc.controls[3]=incomingAlpha;
        }
        vkCmdBindDescriptorSets(commandBuffer_,VK_PIPELINE_BIND_POINT_GRAPHICS,
            panoramaPipelineLayout_,0,1,&panoramaTexture_.descriptor,0,nullptr);
        vkCmdPushConstants(commandBuffer_,panoramaPipelineLayout_,
            VK_SHADER_STAGE_FRAGMENT_BIT,0,sizeof(pc),&pc);
        vkCmdDraw(commandBuffer_,3,1,0,0);
    }
#endif

    const float seconds = std::chrono::duration<float>(
        std::chrono::steady_clock::now() - animationStart_).count();
    const Mat4 projView = multiply(projection(xrView.fov, 0.05F, 100.0F), viewMatrix(xrView.pose));
    // First visible Liquid Room demonstration: a synthetic, labelled quad,
    // NOT a detected wall. Spatial-surface binding comes in the next stage.
    bool showSceneMesh=false;
    bool sceneOcclusion=false;
    float sceneDepthBias=0.002f;
    bool liquidEnabled=true;
    float liquidOpacity=0.42f;
    int maxLiquidWalls=3;
    bool includeFloorCeiling=true;
    int wallShaderMode=0;
    bool cycleWallShaders=true;
    bool differentShaderPerSurface=false;
    float wallCycleSeconds=30.f;
    std::array<float,3> wallColor{0.12f,0.55f,1.0f};
    float solidOpacity=0.85f;
    float globalSpeed=1.0f;
    bool artworksAnimated=true;
    int motionMode=0;
    float motionAmplitude=0.25f;
#ifdef VOXEN_WITH_IMGUI
    showSceneMesh=imguiCarousel_.showSceneMesh;
    sceneOcclusion=imguiCarousel_.sceneOcclusion;
    sceneDepthBias=std::clamp(imguiCarousel_.sceneDepthBias,0.f,0.01f);
    liquidEnabled=imguiCarousel_.liquidRoom && (editingMode() || immersiveSceneActive_);
    liquidOpacity=std::clamp(imguiCarousel_.liquidOpacity,0.0f,0.6f);
    maxLiquidWalls=std::clamp(imguiCarousel_.maxLiquidWalls,1,8);
    includeFloorCeiling=imguiCarousel_.includeFloorCeiling;
    wallShaderMode=imguiCarousel_.wallShaderMode;
    cycleWallShaders=imguiCarousel_.cycleWallShaders;
    differentShaderPerSurface=imguiCarousel_.differentShaderPerSurface;
    wallCycleSeconds=std::clamp(imguiCarousel_.wallCycleSeconds,10.f,90.f);
    wallColor={imguiCarousel_.wallColor[0],imguiCarousel_.wallColor[1],imguiCarousel_.wallColor[2]};
    solidOpacity=imguiCarousel_.wallSolidOpacity;
    globalSpeed=imguiCarousel_.animationSpeed;
    artworksAnimated=imguiCarousel_.animateArtworks;
    motionMode=imguiCarousel_.artworkMotion;
    motionAmplitude=std::clamp(imguiCarousel_.motionAmplitude,0.0f,0.5f);
#endif
#ifdef VOXEN_WITH_GLB_IMPORT
    // glTF node world matrices are column-major, matching Vulkan push constants.
    // The prototype intentionally uses the existing lighting shader (not PBR).
    if((glbPlaced_ || glbPreview_) && glbPipeline_!=VK_NULL_HANDLE && (glbPreview_ || (glbInGallery_ ? (!editingMode() && !immersiveSceneActive_) : (editingMode() || immersiveSceneActive_)))) {
        bool original=glbOriginalPipeline_!=VK_NULL_HANDLE;
#ifdef VOXEN_WITH_IMGUI
        original=original && imguiCarousel_.glbMaterialMode==0;
#endif

        const float elapsed=std::chrono::duration<float>(std::chrono::steady_clock::now()-materialStart_).count();
        const float clipTime=effectClipDuration_>0?std::fmod(elapsed,effectClipDuration_):elapsed;
        std::vector<Mat4> poses;
        if(effectClipDuration_>0) {
            poses.reserve(effectSceneNodes_.size());
            for(const auto& node:effectSceneNodes_) {
                const auto values=animatedLocal(node,clipTime);
                Mat4 local{};
                std::copy(values.begin(),values.end(),local.m);
                poses.push_back(node.parent<0?local:multiply(poses[node.parent],local));
            }
        }
        for(const auto& part:glbPrimitives_) {
            if(part.indexCount==0)continue;
            Mat4 node{};
            std::copy(part.worldMatrix.begin(),part.worldMatrix.end(),node.m);
            const auto root=modelMatrix(glbPlacement_[0],glbPlacement_[1],glbScale_,glbPlacement_[2]);
            if(!poses.empty())node=poses[part.nodeIndex];
            if(part.effect.kind!=GltfEffect::None) {
                const bool smoke=part.effect.kind==GltfEffect::Smoke;
                const auto pipeline=smoke?openbrushSmokePipeline_:openbrushSnowPipeline_;
                const auto atlas=part.textureIndex>=0?glbTextures_[part.textureIndex].descriptor:openbrushSmokeTexture_.descriptor;
                if(!pipeline || (smoke && !atlas)) continue;
                const Mat4 model=multiply(root,node), mvp=multiply(projView,model);
                const auto mv=multiply(viewMatrix(xrView.pose),model);
                // Invert the linear model-view transform to face each eye,
                // retaining the emitter's local X/Y scale for billboard size.
                const float* m=mv.m;
                const std::array<float,3> right{m[5]*m[10]-m[9]*m[6],m[9]*m[2]-m[1]*m[10],m[1]*m[6]-m[5]*m[2]};
                const std::array<float,3> up{m[8]*m[6]-m[4]*m[10],m[0]*m[10]-m[8]*m[2],m[4]*m[2]-m[0]*m[6]};
                const float det=m[0]*right[0]+m[4]*right[1]+m[8]*right[2];
                if(std::abs(det)<1e-20f) continue;
                openbrush::SmokeCameraPush push{};
                std::copy_n(mvp.m,16,push.viewProjection.begin());
                const float sx=std::hypot(m[0],m[1],m[2])/det,sy=std::hypot(m[4],m[5],m[6])/det;
                for(int k=0;k<3;++k){push.right[k]=right[k]*sx;push.up[k]=up[k]*sy;}
                const float time=part.effect.loopSeconds>0?std::fmod(elapsed,part.effect.loopSeconds):clipTime;
                push.settings[0]=time*part.effect.speed;
                vkCmdBindPipeline(commandBuffer_,VK_PIPELINE_BIND_POINT_GRAPHICS,pipeline);
                if(smoke) vkCmdBindDescriptorSets(commandBuffer_,VK_PIPELINE_BIND_POINT_GRAPHICS,openbrushSmokePipelineLayout_,
                                                  0,1,&atlas,0,nullptr);
                vkCmdPushConstants(commandBuffer_,openbrushSmokePipelineLayout_,VK_SHADER_STAGE_VERTEX_BIT,0,sizeof(push),&push);
                const VkDeviceSize offset=0;
                vkCmdBindVertexBuffers(commandBuffer_,0,1,&part.vertexBuffer,&offset);
                vkCmdBindIndexBuffer(commandBuffer_,part.indexBuffer,0,VK_INDEX_TYPE_UINT32);
                vkCmdDrawIndexed(commandBuffer_,part.indexCount,1,0,0,0);
                continue;
            }
            const bool textured=original && glbTexturedPipeline_!=VK_NULL_HANDLE &&
                part.textureIndex>=0 && static_cast<size_t>(part.textureIndex)<glbTextures_.size() &&
                glbTextures_[part.textureIndex].descriptor!=VK_NULL_HANDLE;
            const auto& shader=part.shader;
            const auto procedural=original && shader.program>=0 ? materialPipelines_.at(shader.program) : VK_NULL_HANDLE;
            const auto active=procedural ? procedural : original?(textured?glbTexturedPipeline_:glbOriginalPipeline_):glbPipeline_;
            const auto layout=textured && !procedural?glbTexturePipelineLayout_:pipelineLayout_;
            vkCmdBindPipeline(commandBuffer_,VK_PIPELINE_BIND_POINT_GRAPHICS,active);
            if(textured && !procedural) {
                const auto set=glbTextures_[part.textureIndex].descriptor;
                vkCmdBindDescriptorSets(commandBuffer_,VK_PIPELINE_BIND_POINT_GRAPHICS,layout,0,1,&set,0,nullptr);
            }
            ProceduralPushConstants pc{multiply(projView,multiply(root,node)),{0.f,0.f,0.52f,1.f}};
            if(original)std::copy(part.baseColor.begin(),part.baseColor.end(),pc.parameters);
            if (procedural) {
                const float elapsed=std::chrono::duration<float>(std::chrono::steady_clock::now()-materialStart_).count();
                const float time=shader.speed ? std::fmod(elapsed*shader.speed+shader.offset,shader.duration) : 0.f;
                struct MaterialPush { Mat4 mvp; std::array<float,4> clock,primary,secondary,tint; };
                static_assert(sizeof(MaterialPush)==128);
                const MaterialPush constants{pc.mvp,{time,time/shader.duration,shader.scale,0},shader.primary,shader.secondary,shader.tint};
                vkCmdPushConstants(commandBuffer_,layout,VK_SHADER_STAGE_VERTEX_BIT|VK_SHADER_STAGE_FRAGMENT_BIT,0,sizeof(constants),&constants);
            } else vkCmdPushConstants(commandBuffer_,layout,VK_SHADER_STAGE_VERTEX_BIT|VK_SHADER_STAGE_FRAGMENT_BIT,0,sizeof(pc),&pc);
            const VkDeviceSize off=0;
            vkCmdBindVertexBuffers(commandBuffer_,0,1,&part.vertexBuffer,&off);
            vkCmdBindIndexBuffer(commandBuffer_,part.indexBuffer,0,VK_INDEX_TYPE_UINT32);
            vkCmdDrawIndexed(commandBuffer_,part.indexCount,1,0,0,0);
        }
    }
#endif
    // Depth-only static real-world mesh: occludes wall fragments behind
    // furniture, but never writes opaque pixels over the passthrough layer.
    if(sceneOcclusion && meshDepthVertexCount_>0 && meshDepthBuffer_!=VK_NULL_HANDLE) {
        vkCmdBindPipeline(commandBuffer_,VK_PIPELINE_BIND_POINT_GRAPHICS,meshDepthPipeline_);
        const VkDeviceSize offset=0;
        vkCmdBindVertexBuffers(commandBuffer_,0,1,&meshDepthBuffer_,&offset);
        const auto mvp=multiply(projView,meshPoseMatrix(meshWirePose_));
        ProceduralPushConstants depthConstants{mvp,{sceneDepthBias,0.f,0.f,0.f}};
        vkCmdPushConstants(commandBuffer_,pipelineLayout_,
            VK_SHADER_STAGE_VERTEX_BIT|VK_SHADER_STAGE_FRAGMENT_BIT,0,sizeof(depthConstants),&depthConstants);
        vkCmdDraw(commandBuffer_,meshDepthVertexCount_,1,0,0);
    }
    const auto& previewDrag=imguiCarousel_.mediaDrag;
    // One quad representation drives placed media and the transient preview.
    // World-space pose is independent of MR anchors until it intersects a plane.
    struct FreeDraw {
        voxen::scene::EnvironmentSurface surface;
        voxen::ui::SurfaceMedia media;
    };
    std::vector<FreeDraw> freeDraws;
    freeDraws.reserve(freeMedia_.size()+1);
    for(const auto& item:freeMedia_) {
        auto plane=freeMediaPlane(item);
        // Object-local motion is evaluated relative to its saved placement.
        const float phase=seconds*item.motionSpeed;
        switch(item.motionMode) {
            case 1:plane.center[1]+=.08f*std::sin(phase);break;
            case 2:plane.center[0]+=.08f*std::sin(phase);break;
            case 3:plane.center[2]+=.08f*std::sin(phase);break;
            case 4:plane.center[0]+=.08f*std::cos(phase);
                   plane.center[2]+=.08f*std::sin(phase);break;
            default:break;
        }
        freeDraws.push_back({plane,{item.kind,item.filename,item.shaderMode}});
    }
    if(editingMode() && imguiCarousel_.mediaPlacementEnabled &&
       controllerTracked_[1] && imguiCarousel_.mediaPreviewSurface<0) {
        const auto& pose=controllerPoses_[1];
        const auto& q=pose.orientation;
        const float d=previewDrag.active?previewDrag.visibleDistance:editorPlacementDistance_;
        voxen::gallery::SavedFreeMedia preview;
        preview.center={pose.position.x-d*2.f*(q.x*q.z+q.w*q.y),
            pose.position.y-d*2.f*(q.y*q.z-q.w*q.x), // normalized below
            pose.position.z-d*(1.f-2.f*(q.x*q.x+q.y*q.y))};
        preview.orientation={q.x,q.y,q.z,q.w};
        const float halfSize=.14f*imguiCarousel_.mediaPreviewScale;
        preview.halfExtents={halfSize,halfSize};
        freeDraws.push_back({freeMediaPlane(preview),
            {imguiCarousel_.mediaToolKind,imguiCarousel_.mediaToolFilename,
                imguiCarousel_.mediaToolShaderMode}});
    }
    const auto resolvedSurfaceMedia=[&](const std::string& uuid)->const voxen::ui::SurfaceMedia* {
        if(previewDrag.active && previewDrag.snapped && previewDrag.snapped->uuid==uuid)
            return &previewDrag.media;
        return imguiCarousel_.mediaEditor.find(uuid);
    };
    const bool hasExplicitWallShader=std::any_of(freeDraws.begin(),freeDraws.end(),
        [](const FreeDraw& item){return item.media.kind==3;}) ||
        (previewDrag.active && previewDrag.snapped &&
        previewDrag.media.kind==3) || std::any_of(
        imguiCarousel_.mediaEditor.assignments().begin(),
        imguiCarousel_.mediaEditor.assignments().end(),
        [](const auto& entry){return entry.second.kind==3;});
    if ((liquidEnabled || hasExplicitWallShader) &&
        (hasExplicitWallShader || wallShaderMode!=0 || liquidOpacity>0.001f) &&
        liquidRoomPipeline_ != VK_NULL_HANDLE && solidWallPipeline_ != VK_NULL_HANDLE && matrixRainPipeline_ != VK_NULL_HANDLE && heppGlowPipeline_ != VK_NULL_HANDLE && phiFieldPipeline_ != VK_NULL_HANDLE && soundDemoPipeline_ != VK_NULL_HANDLE && midnightRidePipeline_ != VK_NULL_HANDLE && rainbowSpiralPipeline_ != VK_NULL_HANDLE && mobiusSpiralPipeline_ != VK_NULL_HANDLE && thereminWavePipeline_ != VK_NULL_HANDLE && geometricKaleidoscopePipeline_ != VK_NULL_HANDLE && mandelbrotZoomPipeline_ != VK_NULL_HANDLE && chromaticEdgesPipeline_ != VK_NULL_HANDLE && cosmicPalettePipeline_ != VK_NULL_HANDLE && synthwaveSunsetPipeline_ != VK_NULL_HANDLE && oceanWavesPipeline_ != VK_NULL_HANDLE && universeWithinPipeline_ != VK_NULL_HANDLE && cyberCityPipeline_ != VK_NULL_HANDLE && voronoiFallPipeline_ != VK_NULL_HANDLE && tanGlitchPipeline_ != VK_NULL_HANDLE) {
        // One slideshow shader shared by all unassigned surfaces and both eyes.
        // Keep solid diagnostic out of the rotation.
        constexpr int demoModes[]={0,2,3,4,5,6,7,10,11,12,13,14,15,16,17,19,20,21,22};
        constexpr int modeCount=static_cast<int>(sizeof(demoModes)/sizeof(demoModes[0]));
        int slideshowMode=wallShaderMode;
        int slideshowIndex=0;
        if(cycleWallShaders) {
            const auto first=std::find(std::begin(demoModes),std::end(demoModes),wallShaderMode);
            const int start=first==std::end(demoModes)?0:static_cast<int>(first-std::begin(demoModes));
            const auto step=static_cast<std::uint64_t>(std::floor(seconds / wallCycleSeconds));
            slideshowIndex=(start+static_cast<int>(step%modeCount))%modeCount;
            slideshowMode=demoModes[slideshowIndex];
        }
        auto choosePipeline=[&](int mode)->VkPipeline {
            switch(mode){
                case 1:return solidWallPipeline_;
                case 2:return matrixRainPipeline_;
                case 3:return heppGlowPipeline_;
                case 4:return phiFieldPipeline_;
                case 5:return mandelbrotZoomPipeline_;
                case 6:return soundDemoPipeline_;
                case 7:return midnightRidePipeline_;
                case 10:return rainbowSpiralPipeline_;
                case 11:return mobiusSpiralPipeline_;
                case 12:return thereminWavePipeline_;
                case 13:return geometricKaleidoscopePipeline_;
                case 14:return chromaticEdgesPipeline_;
                case 15:return cosmicPalettePipeline_;
                case 16:return synthwaveSunsetPipeline_;
                case 17:return oceanWavesPipeline_;
                case 19:return universeWithinPipeline_;
                case 20:return cyberCityPipeline_;
                case 21:return voronoiFallPipeline_;
                case 22:return tanGlitchPipeline_;
                default:return liquidRoomPipeline_;
            }
        };
        // Only verified/tracked wall planes receive a room projection.
        // The synthetic development quad remains a fallback until the native
        // Scene query provider populates EnvironmentSurfaceRegistry.
        bool wallRendered=false;
        struct WallCandidate { const voxen::scene::EnvironmentSurface* surface; float distanceSquared; };
        std::vector<WallCandidate> candidates;
        const auto& camera=xrView.pose.position;
        std::vector<const voxen::scene::EnvironmentSurface*> horizontalSurfaces;
        for(const auto& surface:environmentSurfaces_.surfaces()) {
            if(!surface.tracked || surface.halfExtents[0]<=0.05f ||
               surface.halfExtents[1]<=0.05f)continue;
            if(surface.classification==voxen::scene::SurfaceClass::Floor ||
               surface.classification==voxen::scene::SurfaceClass::Ceiling) {
                if(includeFloorCeiling)horizontalSurfaces.push_back(&surface);
                continue;
            }
            if(surface.classification!=voxen::scene::SurfaceClass::Wall)continue;
            const float dx=surface.center[0]-camera.x;
            const float dy=surface.center[1]-camera.y;
            const float dz=surface.center[2]-camera.z;
            candidates.push_back({&surface,dx*dx+dy*dy+dz*dz});
        }
        // Limit fragment-shader fill cost. Same stable ordering in both eyes.
        std::sort(candidates.begin(),candidates.end(),[](const auto& a,const auto& b) {
            if(a.distanceSquared!=b.distanceSquared)return a.distanceSquared<b.distanceSquared;
            return a.surface->id<b.surface->id;
        });
        const size_t budget=liquidEnabled
            ? std::min(candidates.size(),static_cast<size_t>(maxLiquidWalls)) : 0u;
        // Floor and ceiling are additional planes, not counted against
        // Max walls. Keep each category to one nearest anchor to bound GPU fill.
        std::vector<const voxen::scene::EnvironmentSurface*> selected;
        selected.reserve(budget+2);
        for(size_t i=0;i<budget;i++)selected.push_back(candidates[i].surface);
        // User-assigned shaders are not subject to the global wall budget.
        // This also keeps individually assigned floor/ceiling planes visible.
        for(const auto& surface:environmentSurfaces_.surfaces()) {
            const auto* media=resolvedSurfaceMedia(surface.persistentUuid);
            if(!media || media->kind!=3 ||
                !surface.tracked || surface.halfExtents[0]<=0.05f ||
                surface.halfExtents[1]<=0.05f) continue;
            if(std::find(selected.begin(),selected.end(),&surface)==selected.end())
                selected.push_back(&surface);
        }
        for(auto kind:{voxen::scene::SurfaceClass::Floor,voxen::scene::SurfaceClass::Ceiling}) {
            const voxen::scene::EnvironmentSurface* closest=nullptr;
            float best=1e30f;
            for(const auto* surface:horizontalSurfaces) {
                if(surface->classification!=kind)continue;
                const float dx=surface->center[0]-camera.x;
                const float dy=surface->center[1]-camera.y;
                const float dz=surface->center[2]-camera.z;
                const float distance=dx*dx+dy*dy+dz*dz;
                if(distance<best){best=distance;closest=surface;}
            }
            if(closest && liquidEnabled &&
               std::find(selected.begin(),selected.end(),closest)==selected.end())
                selected.push_back(closest);
        }
        // Stable IDs prevent shaders swapping between walls when the headset moves.
        std::vector<std::uint64_t> surfaceIds;
        surfaceIds.reserve(selected.size());
        for(const auto* surface:selected) surfaceIds.push_back(surface->id);
        std::sort(surfaceIds.begin(),surfaceIds.end());
        surfaceIds.erase(std::unique(surfaceIds.begin(),surfaceIds.end()),surfaceIds.end());
        for(const auto* surface:selected) {
            int activeMode=wallShaderMode;
            if(cycleWallShaders) {
                activeMode=slideshowMode;
                if(differentShaderPerSurface) {
                    const auto it=std::lower_bound(surfaceIds.begin(),surfaceIds.end(),surface->id);
                    const auto rank=static_cast<int>(it-surfaceIds.begin());
                    activeMode=demoModes[(slideshowIndex+rank)%modeCount];
                }
            }
            // Explicit per-surface shader overrides the global/cycling mode.
            const auto* assignment=resolvedSurfaceMedia(surface->persistentUuid);
            if(assignment) {
                if(assignment->kind==3)
                    activeMode=assignment->shaderMode;
                else if(assignment->kind==0 || assignment->kind==1 || assignment->kind==2)
                    continue; // Do not draw an incorrect shader over requested media.
            }
            vkCmdBindPipeline(commandBuffer_,VK_PIPELINE_BIND_POINT_GRAPHICS,choosePipeline(activeMode));
            const Mat4 wallMvp=multiply(projView,surfaceModel(*surface));
            ProceduralPushConstants liquid{wallMvp,{seconds,globalSpeed,1.0F,liquidOpacity}};
            if(activeMode==1) {
                liquid.parameters[0]=wallColor[0];
                liquid.parameters[1]=wallColor[1];
                liquid.parameters[2]=wallColor[2];
                liquid.parameters[3]=solidOpacity;
            } else if(activeMode==2) {
                liquid.parameters[3]=liquidOpacity;
            }
            vkCmdPushConstants(commandBuffer_,pipelineLayout_,
                VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
                0,sizeof(liquid),&liquid);
            vkCmdDraw(commandBuffer_,6,1,0,0);
            wallRendered=true;
        }
        for(const auto& item:freeDraws) {
            if(item.media.kind!=3)continue;
            const int activeMode=item.media.shaderMode;
            vkCmdBindPipeline(commandBuffer_,VK_PIPELINE_BIND_POINT_GRAPHICS,choosePipeline(activeMode));
            const Mat4 mvp=multiply(projView,surfaceModel(item.surface));
            ProceduralPushConstants pc{mvp,{seconds,globalSpeed,1.f,
                std::max(liquidOpacity,.42f)}};
            if(activeMode==1) {
                pc.parameters[0]=wallColor[0];
                pc.parameters[1]=wallColor[1];
                pc.parameters[2]=wallColor[2];
                pc.parameters[3]=solidOpacity;
            }
            vkCmdPushConstants(commandBuffer_,pipelineLayout_,
                VK_SHADER_STAGE_VERTEX_BIT|VK_SHADER_STAGE_FRAGMENT_BIT,0,sizeof(pc),&pc);
            vkCmdDraw(commandBuffer_,6,1,0,0);
        }
        const bool hasTrackedPlane=std::any_of(environmentSurfaces_.surfaces().begin(),
            environmentSurfaces_.surfaces().end(),[](const auto& surface){
                return surface.tracked && surface.halfExtents[0]>.05f &&
                    surface.halfExtents[1]>.05f;});
        if(liquidEnabled && !wallRendered && !hasExplicitWallShader && !hasTrackedPlane) {
            const int fallbackMode=cycleWallShaders?slideshowMode:wallShaderMode;
            vkCmdBindPipeline(commandBuffer_,VK_PIPELINE_BIND_POINT_GRAPHICS,choosePipeline(fallbackMode));
            const Mat4 planeMvp=multiply(projView,
                modelMatrix(0.0F,-0.35F,0.65F,-2.25F,0.0F));
            ProceduralPushConstants liquid{planeMvp,{seconds,globalSpeed,1.0F,liquidOpacity}};
            vkCmdPushConstants(commandBuffer_,pipelineLayout_,
                VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
                0,sizeof(liquid),&liquid);
            vkCmdDraw(commandBuffer_,6,1,0,0);
        }
    }
    // Static pictures use the same asynchronous GPU texture cache as gallery
    // portals. Each plane gets a separate descriptor and complete quad; no
    // panoramic spherical mapping or global one-picture restriction.
    if(surfacePicturePipeline_!=VK_NULL_HANDLE) {
        vkCmdBindPipeline(commandBuffer_,VK_PIPELINE_BIND_POINT_GRAPHICS,surfacePicturePipeline_);
        for(const auto& surface:environmentSurfaces_.surfaces()) {
            if(!surface.tracked || surface.halfExtents[0]<=.05f || surface.halfExtents[1]<=.05f)
                continue;
            const auto* assignment=resolvedSurfaceMedia(surface.persistentUuid);
            if(!assignment || assignment->kind!=1)
                continue;
            const auto picture=galleryPictureCache_.find(assignment->filename);
            if(picture==galleryPictureCache_.end() || !picture->second.texture.descriptor)
                continue;
            const auto descriptor=picture->second.texture.descriptor;
            vkCmdBindDescriptorSets(commandBuffer_,VK_PIPELINE_BIND_POINT_GRAPHICS,
                galleryPicturePipelineLayout_,0,1,&descriptor,0,nullptr);
            ProceduralPushConstants pc{multiply(projView,surfaceModel(surface)),{0.f,0.f,0.f,0.f}};
            vkCmdPushConstants(commandBuffer_,galleryPicturePipelineLayout_,
                VK_SHADER_STAGE_VERTEX_BIT|VK_SHADER_STAGE_FRAGMENT_BIT,0,sizeof(pc),&pc);
            vkCmdDraw(commandBuffer_,6,1,0,0);
        }
        for(const auto& item:freeDraws) {
            if(item.media.kind!=1)continue;
            const auto picture=galleryPictureCache_.find(item.media.filename);
            if(picture==galleryPictureCache_.end() || !picture->second.texture.descriptor)continue;
            const auto descriptor=picture->second.texture.descriptor;
            vkCmdBindDescriptorSets(commandBuffer_,VK_PIPELINE_BIND_POINT_GRAPHICS,
                galleryPicturePipelineLayout_,0,1,&descriptor,0,nullptr);
            ProceduralPushConstants pc{multiply(projView,surfaceModel(item.surface)),
                {0.f,0.f,0.f,0.f}};
            vkCmdPushConstants(commandBuffer_,galleryPicturePipelineLayout_,
                VK_SHADER_STAGE_VERTEX_BIT|VK_SHADER_STAGE_FRAGMENT_BIT,0,sizeof(pc),&pc);
            vkCmdDraw(commandBuffer_,6,1,0,0);
        }
    }
    // Media-placement reticle remains a visible world-space marker. Once the
    // preview is near a tracked surface, its outline expands to the full plane.
    if(editingMode() && imguiCarousel_.mediaPlacementEnabled && controllerTracked_[1] &&
       surfacePreviewPipeline_!=VK_NULL_HANDLE) {
        Mat4 preview{};
        bool snapped=false;
        for(const auto& surface:environmentSurfaces_.surfaces())
            if(surface.tracked && imguiCarousel_.mediaPreviewSurface>=0 &&
               surface.id==static_cast<std::uint64_t>(imguiCarousel_.mediaPreviewSurface)) {
                preview=surfaceModel(surface);
                snapped=true;
                break;
            }
        if(!snapped) {
            const auto& pose=controllerPoses_[1];
            const auto& q=pose.orientation;
            const std::array<float,3> dir{
                -2.f*(q.x*q.z+q.w*q.y),-2.f*(q.y*q.z-q.w*q.x),
                -(1.f-2.f*(q.x*q.x+q.y*q.y))};
            const float depth=previewDrag.active?previewDrag.visibleDistance:editorPlacementDistance_;
            preview=modelMatrix(pose.position.x+depth*dir[0],
                pose.position.y+depth*dir[1],
                0.14f*imguiCarousel_.mediaPreviewScale,
                pose.position.z+depth*dir[2]);
        }
        vkCmdBindPipeline(commandBuffer_,VK_PIPELINE_BIND_POINT_GRAPHICS,surfacePreviewPipeline_);
        ProceduralPushConstants pc{multiply(projView,preview),{snapped?1.f:0.f,seconds,0.f,0.f}};
        vkCmdPushConstants(commandBuffer_,pipelineLayout_,
            VK_SHADER_STAGE_VERTEX_BIT|VK_SHADER_STAGE_FRAGMENT_BIT,0,sizeof(pc),&pc);
        vkCmdDraw(commandBuffer_,6,1,0,0);
    }
#ifdef __ANDROID__
    static bool wireframeStateLogged=false;
    if(showSceneMesh && !wireframeStateLogged) {
        __android_log_print(ANDROID_LOG_INFO,"VoxenScene",
            "Wireframe draw requested: vertices=%u pipeline=%d buffer=%d",
            meshWireVertexCount_,meshWirePipeline_!=VK_NULL_HANDLE,
            meshWireBuffer_!=VK_NULL_HANDLE);
        wireframeStateLogged=true;
    }
#endif
    if(showSceneMesh && meshWireVertexCount_>0 && meshWireBuffer_!=VK_NULL_HANDLE) {
        vkCmdBindPipeline(commandBuffer_,VK_PIPELINE_BIND_POINT_GRAPHICS,meshWirePipeline_);
        const VkDeviceSize offset=0;
        vkCmdBindVertexBuffers(commandBuffer_,0,1,&meshWireBuffer_,&offset);
        const auto mvp=multiply(projView,meshPoseMatrix(meshWirePose_));
        ProceduralPushConstants constants{mvp,{0.f,0.f,0.f,0.f}};
        vkCmdPushConstants(commandBuffer_,pipelineLayout_,
            VK_SHADER_STAGE_VERTEX_BIT|VK_SHADER_STAGE_FRAGMENT_BIT,0,sizeof(constants),&constants);
        vkCmdDraw(commandBuffer_,meshWireVertexCount_,1,0,0);
    }
    // Opt-in mechanical-cannon stereo preview. Uses the existing procedural cube
    // vertex shader: no per-frame buffer allocations or unverified XR anchors.
    if(mechanicalCannonPreview_ && mechanicalCannonPipeline_!=VK_NULL_HANDLE) {
        const float sceneSeconds=std::chrono::duration<float>(
            std::chrono::steady_clock::now()-mechanicalCannonStart_).count();
        const auto state=voxen::scene::cannon::evaluate(sceneSeconds);
        const auto parts=voxen::scene::cannon::geometry();
        vkCmdBindPipeline(commandBuffer_,VK_PIPELINE_BIND_POINT_GRAPHICS,mechanicalCannonPipeline_);
        for(const auto& part:parts) {
            const float recoil=state.recoil;
            const float x=part.center.x;
            const float y=part.center.y;
            const float z=-10.f+part.center.z-
                ((part.kind==voxen::scene::cannon::Part::Barrel ||
                  part.kind==voxen::scene::cannon::Part::Breech ||
                  part.kind==voxen::scene::cannon::Part::Muzzle)?recoil:0.f);
            Mat4 model=modelMatrix(x,y,1.f,z,0.f);
            // cube.vert covers [-0.5,0.5] in each axis.
            for(int row=0;row<4;++row) {
                model.m[row]*=part.halfExtents.x*2.f;
                model.m[4+row]*=part.halfExtents.y*2.f;
                model.m[8+row]*=part.halfExtents.z*2.f;
            }
            const auto mvp=multiply(projView,model);
            const bool luminous=part.kind==voxen::scene::cannon::Part::ChargingCore ||
                part.kind==voxen::scene::cannon::Part::CoolingRing ||
                part.kind==voxen::scene::cannon::Part::Muzzle;
            const float intensity=luminous?(state.charging+state.muzzleFlash):0.f;
            ProceduralPushConstants pc{mvp,{seconds,intensity,luminous?1.f:0.f,state.exposure}};
            vkCmdPushConstants(commandBuffer_,pipelineLayout_,
                VK_SHADER_STAGE_VERTEX_BIT|VK_SHADER_STAGE_FRAGMENT_BIT,0,sizeof(pc),&pc);
            vkCmdDraw(commandBuffer_,36,1,0,0);
        }
    if(organicSpherePipeline_!=VK_NULL_HANDLE) {
            vkCmdBindPipeline(commandBuffer_,VK_PIPELINE_BIND_POINT_GRAPHICS,organicSpherePipeline_);
            for(const auto& p:state.projectiles) {
                const auto mvp=multiply(projView,modelMatrix(
                    p.position.x,p.position.y,p.radius,p.position.z,0.f));
                ProceduralPushConstants pc{mvp,{seconds,1.f,4.f+float(p.material),.20f}};
                vkCmdPushConstants(commandBuffer_,pipelineLayout_,
                    VK_SHADER_STAGE_VERTEX_BIT|VK_SHADER_STAGE_FRAGMENT_BIT,0,sizeof(pc),&pc);
                vkCmdDraw(commandBuffer_,48*32*6,1,0,0);
            }
        }
    }
    // Saved scene instances are static 3D Voxen, not floor rings.
    if(!immersiveSceneActive_ && !editingMode() && portalManager_ &&
       galleryCylinderPipeline_!=VK_NULL_HANDLE) {
        vkCmdBindPipeline(commandBuffer_,VK_PIPELINE_BIND_POINT_GRAPHICS,
                          galleryCylinderPipeline_);
        const auto portals=portalManager_->visible();
        const auto count=std::min<std::size_t>(portals.size(),64);
        for(std::size_t i=0;i<count;++i) {
            const auto& p=portals[i];
            if(suppressedPortalId_ && p.id==*suppressedPortalId_)continue;
            const auto& xyz=(galleryDragging_ && galleryDragFloorValid_ &&
                selectedPortalId_ && p.id==*selectedPortalId_)
                ? galleryDraggedPose_.positionMeters : p.localPose.positionMeters;
            const float s=std::clamp(p.scale,0.1f,4.f);
            const Mat4 mvp=multiply(projView,
                modelMatrix(xyz[0],xyz[1]+0.8f*s,0.4f*s,xyz[2],0.f));
            const auto preview=scenePreviewCache_.find(p.sceneId);
            const float preset=preview==scenePreviewCache_.end()?0.f:
                float(preview->second.materialPreset%8u);
            const float shaderPreset=p.surface.kind==voxen::gallery::PortalSurfaceKind::Procedural
                ? float(p.surface.proceduralShaderMode) : preset;
            const float selected=(selectedPortalId_ && p.id==*selectedPortalId_) ? 1.5f : 1.f;
            const bool useBackground=p.surface.kind==voxen::gallery::PortalSurfaceKind::Procedural;
            const int shaderMode=((p.surface.proceduralShaderMode%3)+3)%3;
            VkPipeline pipeline=galleryCylinderPipeline_;
            if(useBackground) {
                pipeline=shaderMode==0?galleryCylinderMatrixPipeline_:
                    shaderMode==1?galleryCylinderOceanPipeline_:galleryCylinderLiquidPipeline_;
            }
            const auto picture=galleryPictureCache_.find(p.surface.pictureFilename);
            const bool textured=p.surface.kind==voxen::gallery::PortalSurfaceKind::Picture &&
                picture!=galleryPictureCache_.end() && picture->second.texture.descriptor;
            if(textured) {
                pipeline=galleryCylinderPicturePipeline_;
                const auto descriptor=picture->second.texture.descriptor;
                vkCmdBindDescriptorSets(commandBuffer_,VK_PIPELINE_BIND_POINT_GRAPHICS,
                    galleryPicturePipelineLayout_,0,1,&descriptor,0,nullptr);
            }
            vkCmdBindPipeline(commandBuffer_,VK_PIPELINE_BIND_POINT_GRAPHICS,pipeline);
            ProceduralPushConstants pc{mvp,{seconds,useBackground?1.f:selected,
                useBackground?1.f:shaderPreset,
                float(static_cast<int>(p.surface.kind))}};
            vkCmdPushConstants(commandBuffer_,pipelineLayout_,
                VK_SHADER_STAGE_VERTEX_BIT|VK_SHADER_STAGE_FRAGMENT_BIT,
                0,sizeof(pc),&pc);
            vkCmdDraw(commandBuffer_,48*6,1,0,0);
        }
        // DISPOSE preview follows the right controller until trigger release.
        if(pendingGalleryFloorAction_==1 && controllerTracked_[1]) {
            const auto& pose=controllerPoses_[1];
            const auto& q=pose.orientation;
            const float dx=-2.f*(q.x*q.z+q.w*q.y);
            const float dy=-2.f*(q.y*q.z-q.w*q.x);
            const float dz=-(1.f-2.f*(q.x*q.x+q.y*q.y));
            const Mat4 mvp=multiply(projView,modelMatrix(
                pose.position.x+galleryPlacementDistance_*dx,
                pose.position.y+galleryPlacementDistance_*dy,
                0.25f,pose.position.z+galleryPlacementDistance_*dz,0.f));
            ProceduralPushConstants pc{mvp,{seconds,1.f,4.f,0.5f}};
            vkCmdPushConstants(commandBuffer_,pipelineLayout_,
                VK_SHADER_STAGE_VERTEX_BIT|VK_SHADER_STAGE_FRAGMENT_BIT,
                0,sizeof(pc),&pc);
            vkCmdDraw(commandBuffer_,48*6,1,0,0);
        }
    }
    // Cheap optical skeleton: thin white translucent finger segments and palm.
    // This is a visual approximation, not Meta's system hand mesh. No buffers
    // allocated per frame, no gesture click actions, Gallery scene only.
    if(immersiveSceneActive_ && !editingMode() &&
       handOutlinePipeline_!=VK_NULL_HANDLE) {
        constexpr std::array<std::array<int,5>,5> chains{{
            {{XR_HAND_JOINT_WRIST_EXT,XR_HAND_JOINT_THUMB_METACARPAL_EXT,
              XR_HAND_JOINT_THUMB_PROXIMAL_EXT,XR_HAND_JOINT_THUMB_DISTAL_EXT,
              XR_HAND_JOINT_THUMB_TIP_EXT}},
            {{XR_HAND_JOINT_WRIST_EXT,XR_HAND_JOINT_INDEX_METACARPAL_EXT,
              XR_HAND_JOINT_INDEX_PROXIMAL_EXT,XR_HAND_JOINT_INDEX_DISTAL_EXT,
              XR_HAND_JOINT_INDEX_TIP_EXT}},
            {{XR_HAND_JOINT_WRIST_EXT,XR_HAND_JOINT_MIDDLE_METACARPAL_EXT,
              XR_HAND_JOINT_MIDDLE_PROXIMAL_EXT,XR_HAND_JOINT_MIDDLE_DISTAL_EXT,
              XR_HAND_JOINT_MIDDLE_TIP_EXT}},
            {{XR_HAND_JOINT_WRIST_EXT,XR_HAND_JOINT_RING_METACARPAL_EXT,
              XR_HAND_JOINT_RING_PROXIMAL_EXT,XR_HAND_JOINT_RING_DISTAL_EXT,
              XR_HAND_JOINT_RING_TIP_EXT}},
            {{XR_HAND_JOINT_WRIST_EXT,XR_HAND_JOINT_LITTLE_METACARPAL_EXT,
              XR_HAND_JOINT_LITTLE_PROXIMAL_EXT,XR_HAND_JOINT_LITTLE_DISTAL_EXT,
              XR_HAND_JOINT_LITTLE_TIP_EXT}}
        }};
        vkCmdBindPipeline(commandBuffer_,VK_PIPELINE_BIND_POINT_GRAPHICS,handOutlinePipeline_);
        auto drawSegment=[&](const XrVector3f& a,const XrVector3f& b,float thickness) {
            const float dx=b.x-a.x,dy=b.y-a.y,dz=b.z-a.z;
            const float len=std::sqrt(dx*dx+dy*dy+dz*dz);
            if(len<0.002f || len>0.20f)return;
            const float ux=dx/len,uy=dy/len,uz=dz/len;
            const float rx=std::fabs(uy)<0.95f?0.f:1.f;
            const float ry=std::fabs(uy)<0.95f?1.f:0.f;
            const float sx=ry*uz,sy=-rx*uz,sz=rx*uy-ry*ux;
            const float sl=std::sqrt(sx*sx+sy*sy+sz*sz);
            if(sl<1e-5f)return;
            const float nx=sx/sl,ny=sy/sl,nz=sz/sl;
            const float tx=uy*nz-uz*ny,ty=uz*nx-ux*nz,tz=ux*ny-uy*nx;
            Mat4 model=modelMatrix((a.x+b.x)*0.5f,(a.y+b.y)*0.5f,1.f,
                                   (a.z+b.z)*0.5f,0.f);
            model.m[0]=nx*thickness;model.m[1]=ny*thickness;model.m[2]=nz*thickness;
            model.m[4]=ux*len;model.m[5]=uy*len;model.m[6]=uz*len;
            model.m[8]=tx*thickness;model.m[9]=ty*thickness;model.m[10]=tz*thickness;
            ProceduralPushConstants pc{multiply(projView,model),{0.f,0.f,0.f,0.f}};
            vkCmdPushConstants(commandBuffer_,pipelineLayout_,
                VK_SHADER_STAGE_VERTEX_BIT|VK_SHADER_STAGE_FRAGMENT_BIT,0,sizeof(pc),&pc);
            vkCmdDraw(commandBuffer_,36,1,0,0);
        };
        for(const auto& hand:holographicHands_) {
            if(!hand.tracked)continue;
            for(const auto& chain:chains) {
                for(int i=0;i<4;++i)
                    drawSegment(hand.joints[chain[i]],hand.joints[chain[i+1]],0.012f);
            }
            // Connect knuckles into a visible translucent palm outline.
            constexpr std::array<int,5> knuckles{{
                XR_HAND_JOINT_THUMB_METACARPAL_EXT,XR_HAND_JOINT_INDEX_METACARPAL_EXT,
                XR_HAND_JOINT_MIDDLE_METACARPAL_EXT,XR_HAND_JOINT_RING_METACARPAL_EXT,
                XR_HAND_JOINT_LITTLE_METACARPAL_EXT
            }};
            for(int i=0;i<4;++i)
                drawSegment(hand.joints[knuckles[i]],hand.joints[knuckles[i+1]],0.014f);
        }
    }
    // Sample the decoded MP3 timeline at MediaPlayer's actual playback time.
    // The expensive decode/FFT runs off the XR render thread; Vulkan only
    // receives a few scalar modulation values in existing push constants.
    const auto musicFeatures = mp3Library_.currentFeatures();
    float musicPulse = 0.f, musicBass = 0.f, musicMid = 0.f;
#ifdef VOXEN_WITH_IMGUI
    const bool reactive = imguiCarousel_.audioReactiveEnabled &&
        imguiCarousel_.musicSource == 1 && imguiCarousel_.musicPlaying &&
        mp3Library_.analysisReady();
    const float sensitivity = std::clamp(imguiCarousel_.audioReactiveSensitivity,0.f,12.f);
    if(reactive) {
        if(imguiCarousel_.audioReactiveDensity)
            musicPulse = std::clamp(musicFeatures.rms * sensitivity,0.f,0.5f);
        if(imguiCarousel_.audioReactiveSpeed)
            musicBass = std::clamp(musicFeatures.bass * sensitivity * 4.f,0.f,0.8f);
        if(imguiCarousel_.audioReactiveHue)
            musicMid = std::clamp(musicFeatures.mid * sensitivity * 4.f,0.f,0.5f);
    }
#endif
    // Render each preset independently: one unavailable effect must not
    // suppress every other Voxen in the scene.
    {
        auto paintPlasma=[&](const PlasmaVoxen& v){
            const VkPipeline effectPipeline=
                v.preset==1 ? voxenSpheresPipeline_ :
                v.preset==2 ? (
#ifdef VOXEN_WITH_IMGUI
                imguiCarousel_.mandelbulbLighting ? voxenMandelbulbLitPipeline_ :
#endif
                voxenMandelbulbPipeline_) :
                v.preset==3 ? voxenAttractorPipeline_ : v.preset==4 ? organicSpherePipeline_ :
                v.preset==5 ? torusKnotPipeline_ : v.preset==6 ? spikeBloomPipeline_ :
                v.preset==7 ? jellyfishPipeline_ : v.preset==8 ? earthwormPipeline_ : v.preset==9 ? cloudPipeline_ : v.preset==10 ? metaballsPipeline_ : v.preset==11 ? tentacleCreaturePipeline_ : v.preset==12 ? voxenFractalPyramidPipeline_ : v.preset==13 ? voxenPhyllotaxisPipeline_ : v.preset==14 ? voxenStickmanEchoPipeline_ : v.preset==15 ? voxenCacodemonPipeline_ : v.preset==16 ? voxenGoldeenPipeline_ : v.preset==17 ? voxenPbrSmilePipeline_ : v.preset==18 ? voxenCubeCloudPipeline_ : v.preset==19 ? voxenRubikCubePipeline_ : voxenPlasmaPipeline_;
            if(effectPipeline==VK_NULL_HANDLE)return;
            vkCmdBindPipeline(commandBuffer_,VK_PIPELINE_BIND_POINT_GRAPHICS,effectPipeline);
            const Mat4 mvp=multiply(projView,modelMatrix(
                v.position[0],v.position[1],v.scale,v.position[2],0.f));
            // For Mandelbulbs, pack material into the otherwise unchanged float slot.
            // Density remains in [0.3,2.0], while material uses multiples of 4.
            const float packedDensity=v.preset==2 ? v.density+4.0f*float(v.material) : v.density;
            ProceduralPushConstants pc{mvp,{seconds,v.speed*(1.f+musicBass),v.hue+(v.preset>=4?float(v.material):0.f)+musicMid*0.12f,v.preset>=4 ? std::clamp(v.density*0.20f+musicPulse*0.12f,0.06f,0.40f) : packedDensity}};
            const bool flatSurface=(v.preset==0 || v.preset==1 || v.preset>=12);
            if(flatSurface) {
                VolumePushConstants volume{};
                volume.mvp=pc.mvp;
                for(int k=0;k<4;++k)volume.parameters[k]=pc.parameters[k];
                volume.eyeLocal[0]=float(v.flatVolume);
                vkCmdPushConstants(commandBuffer_,pipelineLayout_,
                    VK_SHADER_STAGE_VERTEX_BIT|VK_SHADER_STAGE_FRAGMENT_BIT,
                    0,sizeof(volume),&volume);
            } else {
                vkCmdPushConstants(commandBuffer_,pipelineLayout_,
                    VK_SHADER_STAGE_VERTEX_BIT|VK_SHADER_STAGE_FRAGMENT_BIT,0,sizeof(pc),&pc);
            }
            if(v.preset==2){
                const auto& lod=mandelbulbLods_[std::clamp(v.lodLevel,0,2)];
                if(lod.indexCount>0){
                    VkDeviceSize offset=0;
                    vkCmdBindVertexBuffers(commandBuffer_,0,1,&lod.vertexBuffer,&offset);
                    vkCmdBindIndexBuffer(commandBuffer_,lod.indexBuffer,0,VK_INDEX_TYPE_UINT32);
                    vkCmdDrawIndexed(commandBuffer_,lod.indexCount,1,0,0,0);
                }
            }else{
                const uint32_t vertices=flatSurface
                    ? ((v.flatVolume==2 ? 24u : (v.flatVolume==0 ? 36u : 32u*16u*6u)))
                    : (v.preset==11 ? (24*16*6+8*12*6*6) :
                       (v.preset==8 ? 12*11*6 : (v.preset==10 ? 32*24*6 :
                       (v.preset==7 ? 24*16*6 :
                       (v.preset>=4 ? 48*32*6 : (v.preset==3 ? 24*18*2 : 6))))));
                vkCmdDraw(commandBuffer_,vertices,1,0,0);
            }
        };
        for(const auto& v:voxens_) {
            // Legacy emitter IDs are preserved in save files, but their
            // synthetic animation is retired. Smoke points use Vulkan below.
            if(v.preset>=20)continue;
            paintPlasma(v);
        }
        // Reuse the existing procedural GPU Spike Bloom pipeline (preset 6).
        // Loaded miniature spike ball follows each tracked index tip.
        if(immersiveSceneActive_ && !editingMode()) {
            for(const auto& hand:holographicHands_) {
                if(!hand.tracked)continue;
                const auto& tip=hand.joints[XR_HAND_JOINT_PALM_EXT];
                PlasmaVoxen loaded{};
                loaded.preset=6;
                loaded.position={tip.x,tip.y,tip.z};
                loaded.scale=0.065f;
                loaded.hue=0.08f;
                loaded.speed=1.5f;
                paintPlasma(loaded);
            }
        }
        for(const auto& p:spikeProjectiles_) {
            PlasmaVoxen orb{};
            orb.preset=6;
            orb.position=p.position;
            orb.scale=p.radius*2.f;
            orb.hue=0.08f;
            orb.speed=2.0f;
            paintPlasma(orb);
        }
        for(const auto& e:spikeImpacts_) {
            PlasmaVoxen flash{};
            flash.preset=6;
            flash.position=e.position;
            const float duration=e.explosion?0.5f:0.2f;
            const float phase=std::clamp(e.age/duration,0.f,1.f);
            flash.scale=e.radius*(e.explosion?1.f+3.f*phase:1.f+phase);
            flash.hue=0.13f;
            flash.speed=4.f;
            flash.density=std::max(0.3f,1.f-phase);
            paintPlasma(flash);
        }
#ifdef VOXEN_WITH_IMGUI
        // Only one right-hand tool preview can be active at once.
        // The placement reference follows the same distance for native brushes
        // and Voxens, without adding a persistent object to the scene.
        if(editingMode() && imguiCarousel_.voxenPaintEnabled &&
           !imguiCarousel_.mediaPlacementEnabled &&
#ifdef VOXEN_WITH_GLB_IMPORT
           !glbPreview_ &&
#endif
           controllerTracked_[1] && !panelAimed_) {
            const auto& pose=controllerPoses_[1];
            const auto& q=pose.orientation;
            const float dx=-2.f*(q.x*q.z+q.w*q.y);
            const float dy=-2.f*(q.y*q.z-q.w*q.x);
            const float dz=-(1.f-2.f*(q.x*q.x+q.y*q.y));
            PlasmaVoxen preview;
            preview.preset=imguiCarousel_.particlePaintEnabled ? 4 : imguiCarousel_.voxenPreset;
            preview.flatVolume=imguiCarousel_.flatVoxenVolume;
            preview.position={pose.position.x+editorPlacementDistance_*dx,
                              pose.position.y+editorPlacementDistance_*dy,
                              pose.position.z+editorPlacementDistance_*dz};
            preview.scale=0.1f*std::clamp(imguiCarousel_.voxenScale,0.18f,
                imguiCarousel_.particlePaintEnabled ? 6.f : 0.60f);
            preview.hue=imguiCarousel_.particlePaintEnabled ?
                imguiCarousel_.smokeRgb[0] : imguiCarousel_.voxenHue;
            preview.density=imguiCarousel_.voxenDensity;
            preview.speed=imguiCarousel_.voxenSpeed;
            preview.material=preview.preset>=4 ?
                std::clamp(imguiCarousel_.voxenMaterial,0,11) :
                std::clamp(imguiCarousel_.mandelbulbMaterial,0,2);
            preview.lodLevel=1; // Stable medium LOD for Mandelbulb preview.
            paintPlasma(preview);
        }

#endif
    }
#ifdef VOXEN_WITH_IMGUI
    // Render world-space OpenBrush meshes and native particles before the UI.
    // The carousel has depth testing disabled and must be composed last.
    if ((immersiveSceneActive_ && !openbrushMeshGpu_.empty() ||
         !nativeParticleGpu_.empty()) && openbrushMeshPipeline_) {
        std::array<float,16> vp{};
        std::copy(std::begin(projView.m),std::end(projView.m),vp.begin());
#ifdef VOXEN_WITH_GLB_IMPORT
        voxen::render::openbrush::SmokeCameraPush smoke{};
        smoke.viewProjection=vp;
        const auto& rotation=xrView.pose.orientation;
        const float sx=rotation.x,sy=rotation.y,sz=rotation.z,sw=rotation.w;
        smoke.right={1.f-2.f*(sy*sy+sz*sz),2.f*(sx*sy+sw*sz),2.f*(sx*sz-sw*sy),0.f};
        smoke.up={2.f*(sx*sy-sw*sz),1.f-2.f*(sx*sx+sz*sz),2.f*(sy*sz+sw*sx),0.f};
        static const auto smokeStart=std::chrono::steady_clock::now();
        smoke.settings[0]=std::chrono::duration<float>(
            std::chrono::steady_clock::now()-smokeStart).count();
        // Runtime strokes override these per draw. External .vxmesh keeps defaults.
        smoke.settings[1]=0.f;
        smoke.settings[2]=1.f;
        smoke.settings[3]=0.f;
        if(immersiveSceneActive_)openbrushMeshGpu_.record(commandBuffer_,openbrushMeshPipeline_,
            openbrushMeshPipelineLayout_,vp,openbrushSmokePipeline_,
            openbrushSmokePipelineLayout_,openbrushSmokeTexture_.descriptor,&smoke);
        nativeParticleGpu_.record(commandBuffer_,openbrushMeshPipeline_,
            openbrushMeshPipelineLayout_,vp,
            openbrushSmokePipeline_,openbrushSmokePipelineLayout_,
            openbrushSmokeTexture_.descriptor,&smoke,
            openbrushFirePipeline_,openbrushSmokePipelineLayout_,
            openbrushSnowPipeline_,openbrushSmokePipelineLayout_,
            openbrushEmbersPipeline_,openbrushSmokePipelineLayout_,
            openbrushBubblesPipeline_,openbrushSmokePipelineLayout_,
            openbrushLightningPipeline_,openbrushSmokePipelineLayout_,
            openbrushNeonTrailsPipeline_,openbrushSmokePipelineLayout_,
            openbrushMagicDustPipeline_,openbrushSmokePipelineLayout_,
            openbrushChromaticWavePipeline_,openbrushSmokePipelineLayout_,
            openbrushElectricityPipeline_,openbrushSmokePipelineLayout_,
            openbrushSunPipeline_,openbrushSmokePipelineLayout_,
            openbrushChaosCityPipeline_,openbrushSmokePipelineLayout_);
#else
        if(immersiveSceneActive_)openbrushMeshGpu_.record(commandBuffer_,openbrushMeshPipeline_,openbrushMeshPipelineLayout_,vp);
#endif
    }
    // Minimal native eight-page carousel scaffold, left-hand anchored.
    if (imguiCarousel_.visible && controllerTracked_[0] && imguiSurface_.ready() && imguiPanelPipeline_ != VK_NULL_HANDLE) {
        const auto& cp=controllerPoses_[0].position;
        // Keep the panel at a readable distance from both eyes, rather than
        // having the left controller push it through the headset near plane.
        const auto& eye=xrView.pose.position;
        float px=cp.x, py=cp.y+0.17f, pz=cp.z;
        const float dx=px-eye.x, dz=pz-eye.z;
        const float distance=std::sqrt(dx*dx+dz*dz);
        if (distance<0.55f) {
            // Eye/controller coincidence: use the tracked eye's forward direction.
            const auto& q=xrView.pose.orientation;
            const float fx=-2.0f*(q.x*q.z+q.w*q.y);
            const float fz=-(1.0f-2.0f*(q.x*q.x+q.y*q.y));
            const float inv=distance>0.05f ? 1.0f/distance : 0.0f;
            px=eye.x+(inv>0.0f?dx*inv:fx)*0.70f;
            pz=eye.z+(inv>0.0f?dz*inv:fz)*0.70f;
        }
        // Normal faces the eyes. 22 cm high, with base near the controller.
        const float yaw=std::atan2(eye.x-px,eye.z-pz);
        Mat4 menuModel=modelMatrix(px,py,0.22f,pz,yaw);
        menuModel.m[5]*=(672.f/512.f);
        const Mat4 menuMvp=multiply(projView,menuModel);
        ProceduralPushConstants menu{menuMvp,{seconds,1.0f,1.0f,float(nativeMenuPage_)}};
        vkCmdBindPipeline(commandBuffer_,VK_PIPELINE_BIND_POINT_GRAPHICS,imguiPanelPipeline_);
        VkDescriptorSet textureSet=imguiSurface_.descriptor();
        vkCmdBindDescriptorSets(commandBuffer_,VK_PIPELINE_BIND_POINT_GRAPHICS,
            imguiPanelPipelineLayout_,0,1,&textureSet,0,nullptr);
        vkCmdPushConstants(commandBuffer_,imguiPanelPipelineLayout_,
            VK_SHADER_STAGE_VERTEX_BIT,
            0,sizeof(menu),&menu);
        vkCmdDraw(commandBuffer_,6,1,0,0);
    }
#endif
    // Ray is shown only on the right controller when it points at the UI.
#ifdef VOXEN_WITH_IMGUI
    if(controllerTracked_[1] &&
       (panelAimed_ || (!editingMode() && !immersiveSceneActive_ &&
                         pendingGalleryFloorAction_==0 && portalManager_ &&
                         portalManager_->localized()))) {
        vkCmdBindPipeline(commandBuffer_,VK_PIPELINE_BIND_POINT_GRAPHICS,laserPipeline_);
        float length=panelAimed_?std::max(0.05f,panelHitDistance_):5.0f;
        if(!panelAimed_ && galleryHoveredId_) {
            const auto& hand=controllerPoses_[1];
            const auto& q=hand.orientation;
            const std::array<float,3> forward{
                -2.f*(q.x*q.z+q.w*q.y),
                -2.f*(q.y*q.z-q.w*q.x),
                -(1.f-2.f*(q.x*q.x+q.y*q.y))};
            for(const auto& portal:portalManager_->visible()) {
                if(portal.id!=*galleryHoveredId_)continue;
                const auto& p=portal.localPose.positionMeters;
                const float dx=p[0]-hand.position.x,dy=p[1]-hand.position.y,
                    dz=p[2]-hand.position.z;
                length=std::clamp(dx*forward[0]+dy*forward[1]+dz*forward[2],
                                  0.05f,5.f);
                break;
            }
        }
        const Mat4 beamMvp=multiply(projView,laserMatrix(controllerPoses_[1],length));
        ProceduralPushConstants constants{beamMvp,{seconds,1.0F,1.0F,0.0F}};
        vkCmdPushConstants(commandBuffer_,pipelineLayout_,
            VK_SHADER_STAGE_VERTEX_BIT|VK_SHADER_STAGE_FRAGMENT_BIT,0,sizeof(constants),&constants);
        vkCmdDraw(commandBuffer_,36,1,0,0);
    }
    // Native brushes use the scalable preview sphere rendered above.
    // The old blue circular controller reticle is intentionally removed.

#endif
    // Stereo-consistent white wipe. Use attachment clears within the existing
    // render pass (no extra shader/pipeline or GPU allocation). White coverage
    // grows bottom-to-top, then recedes top-to-bottom in the Gallery.
    // Clear alpha=1 to mask passthrough while the white layer is present.
    if(transitionWhiteCoverage_>0.f) {
        const auto fullHeight=static_cast<uint32_t>(eye.height);
        const uint32_t covered=std::min(fullHeight,
            static_cast<uint32_t>(std::ceil(transitionWhiteCoverage_*float(fullHeight))));
        VkClearAttachment attachment{};
        attachment.aspectMask=VK_IMAGE_ASPECT_COLOR_BIT;
        attachment.colorAttachment=0;
        attachment.clearValue.color.float32[0]=1.f;
        attachment.clearValue.color.float32[1]=1.f;
        attachment.clearValue.color.float32[2]=1.f;
        attachment.clearValue.color.float32[3]=1.f;
        VkClearRect rectangle{};
        rectangle.rect.offset={0,static_cast<int32_t>(fullHeight-covered)};
        rectangle.rect.extent={static_cast<uint32_t>(eye.width),covered};
        rectangle.baseArrayLayer=0;
        rectangle.layerCount=1;
        vkCmdClearAttachments(commandBuffer_,1,&attachment,1,&rectangle);
    }
    // Experimental Dots overlay, one instanced draw per eye.
    if (immersiveSceneActive_ && openbrushDotsGpu_.count() && openbrushDotsPipeline_!=VK_NULL_HANDLE) {
        voxen::render::openbrush::DotsCameraPush camera{};
        std::copy(std::begin(projView.m),std::end(projView.m),camera.viewProjection.begin());
        const auto& q=xrView.pose.orientation;
        const float x=q.x,y=q.y,z=q.z,w=q.w;
        camera.cameraRight={1.f-2.f*(y*y+z*z),2.f*(x*y+w*z),2.f*(x*z-w*y),0.f};
        camera.cameraUp={2.f*(x*y-w*z),1.f-2.f*(x*x+z*z),2.f*(y*z+w*x),0.f};
        voxen::render::openbrush::recordDots(commandBuffer_,openbrushDotsPipeline_,
            openbrushDotsPipelineLayout_,openbrushDotsGpu_,camera);
    }
    vkCmdEndRenderPass(commandBuffer_);
    if (gpuTimestampPool_ != VK_NULL_HANDLE)
        vkCmdWriteTimestamp(commandBuffer_, VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT, gpuTimestampPool_, 1);
    checkVk(vkEndCommandBuffer(commandBuffer_), "vkEndCommandBuffer");
    VkSubmitInfo submit{VK_STRUCTURE_TYPE_SUBMIT_INFO}; submit.commandBufferCount=1; submit.pCommandBuffers=&commandBuffer_;
    framePerf.record+=perfMs(recordStart);
    const auto fenceStart=PerfClock::now();
    checkVk(vkQueueSubmit(queue_,1,&submit,fence_), "vkQueueSubmit");
    checkVk(vkWaitForFences(device_,1,&fence_,VK_TRUE,UINT64_MAX), "vkWaitForFences");
    framePerf.fence+=perfMs(fenceStart);
    if (gpuTimestampPool_ != VK_NULL_HANDLE) {
        uint64_t ts[2]{};
        if (vkGetQueryPoolResults(device_,gpuTimestampPool_,0,2,sizeof(ts),ts,sizeof(uint64_t),
                VK_QUERY_RESULT_64_BIT) == VK_SUCCESS && ts[1] >= ts[0]) {
            const float ms = static_cast<float>(ts[1]-ts[0])*timestampPeriodNs_*1e-6f;
            lastGpuMs_ = completedGpuSamples_++ == 0 ? ms : lastGpuMs_*0.9f+ms*0.1f;
        }
    }
}

// Hands shoot procedural Spike Bloom orbs after a fist opens with a forward thrust.
// Projectiles intentionally ignore the room mesh, walls, ceiling and floor.
void XrSwapchainRenderer::advanceHandProjectiles(float dt) {
    dt=std::clamp(dt,0.f,0.05f);
    const bool active=immersiveSceneActive_ && !editingMode();
    if(!active) {
        spikeProjectiles_.clear();
        spikeImpacts_.clear();
        handWasClosed_.fill(false);
        indexExtensionArmed_.fill(false);
        thumbPeakExtension_.fill(0.f);
        palmFiring_.fill(false);
        handShotCooldown_.fill(0.f);
        return;
    }
    // Palm cannon: open hand, palm normal facing away from the headset.
    // The index/little knuckle and wrist/middle-knuckle vectors define the palm plane.
    for(size_t i=0;i<2;++i) {
        const auto& hand=holographicHands_[i];
        if(!hand.tracked) { palmFiring_[i]=false;handShotCooldown_[i]=0.f;continue; }
        const auto& palm=hand.joints[XR_HAND_JOINT_PALM_EXT];
        const auto& index=hand.joints[XR_HAND_JOINT_INDEX_METACARPAL_EXT];
        const auto& little=hand.joints[XR_HAND_JOINT_LITTLE_METACARPAL_EXT];
        const auto& wrist=hand.joints[XR_HAND_JOINT_WRIST_EXT];
        const auto& middle=hand.joints[XR_HAND_JOINT_MIDDLE_METACARPAL_EXT];
        const auto& indexTip=hand.joints[XR_HAND_JOINT_INDEX_TIP_EXT];
        const auto& middleTip=hand.joints[XR_HAND_JOINT_MIDDLE_TIP_EXT];
        const auto& ringTip=hand.joints[XR_HAND_JOINT_RING_TIP_EXT];
        const auto& littleTip=hand.joints[XR_HAND_JOINT_LITTLE_TIP_EXT];
        auto dist=[](const XrVector3f& a,const XrVector3f& b){
            const float x=a.x-b.x,y=a.y-b.y,z=a.z-b.z;
            return std::sqrt(x*x+y*y+z*z);
        };
        const bool open=dist(indexTip,palm)>0.10f && dist(middleTip,palm)>0.11f &&
                        dist(ringTip,palm)>0.095f && dist(littleTip,palm)>0.085f;
        const float ax=little.x-index.x,ay=little.y-index.y,az=little.z-index.z;
        const float bx=middle.x-wrist.x,by=middle.y-wrist.y,bz=middle.z-wrist.z;
        float nx=ay*bz-az*by,ny=az*bx-ax*bz,nz=ax*by-ay*bx;
        // Cross-product orientation reverses between left and right hand.
        const float side=i==0?1.f:-1.f;
        nx*=side;ny*=side;nz*=side;
        const float length=std::sqrt(nx*nx+ny*ny+nz*nz);
        if(length<0.0004f){palmFiring_[i]=false;continue;}
        nx/=length;ny/=length;nz/=length;
        float awayX=palm.x-viewerPosition_[0],awayY=palm.y-viewerPosition_[1],
              awayZ=palm.z-viewerPosition_[2];
        const float awayLength=std::sqrt(awayX*awayX+awayY*awayY+awayZ*awayZ);
        const float facing=awayLength>0.1f?(nx*awayX+ny*awayY+nz*awayZ)/awayLength:0.f;
        // Upward and downward fingers are both accepted. Palm facing still
        // needs to point outward; lower threshold for fingers-down posture.
        const float fingerY=middleTip.y-wrist.y;
        const bool fingersUp=fingerY>0.055f;
        const bool fingersDown=fingerY< -0.055f;
        const float facingOn=fingersDown?0.28f:0.48f;
        const float facingOff=fingersDown?0.12f:0.22f;
        const bool firing=open && facing>(palmFiring_[i]?facingOff:facingOn);
        palmFiring_[i]=firing;
        // Independent index-pointing mode: extended index, other fingers folded.
        const auto& indexBase=hand.joints[XR_HAND_JOINT_INDEX_PROXIMAL_EXT];
        const bool pointing=dist(indexTip,indexBase)>0.073f &&
                            dist(indexTip,palm)>0.105f;
        const bool otherFingersFolded=dist(middleTip,palm)<0.12f &&
                                      dist(ringTip,palm)<0.125f &&
                                      dist(littleTip,palm)<0.12f;
        const bool indexFire=pointing && otherFingersFolded;
        if(!firing && !indexFire) {handShotCooldown_[i]=0.f;continue;}
        handShotCooldown_[i]-=dt;
        if(handShotCooldown_[i]>0.f || spikeProjectiles_.size()>=32)continue;
        // With fingers pointing up, add +45 degrees to launch elevation,
        // retaining the current horizontal azimuth. Fingers down use the
        // unmodified outward palm normal.
        float shotX=nx,shotY=ny,shotZ=nz;
        if(fingersUp) {
            const float horizontal=std::sqrt(nx*nx+nz*nz);
            if(horizontal>1e-4f) {
                constexpr float kPiOver4=0.7853981634f;
                const float elevation=std::clamp(
                    std::atan2(ny,horizontal)+kPiOver4,
                    -1.483529864f,1.483529864f);
                shotX=(nx/horizontal)*std::cos(elevation);
                shotY=std::sin(elevation);
                shotZ=(nz/horizontal)*std::cos(elevation);
            }
        }
        if(indexFire && !firing) {
            // In pointing mode, the index controls both origin and trajectory.
            shotX=indexTip.x-indexBase.x;
            shotY=indexTip.y-indexBase.y;
            shotZ=indexTip.z-indexBase.z;
            const float length=std::sqrt(shotX*shotX+shotY*shotY+shotZ*shotZ);
            if(length<0.035f)continue;
            shotX/=length;shotY/=length;shotZ/=length;
        }
        SpikeProjectile p{};
        p.position=(indexFire && !firing)
            ? std::array<float,3>{indexTip.x+shotX*0.04f,indexTip.y+shotY*0.04f,indexTip.z+shotZ*0.04f}
            : std::array<float,3>{palm.x+shotX*0.075f,palm.y+shotY*0.075f,palm.z+shotZ*0.075f};
        p.velocity={shotX*5.5f,shotY*5.5f,shotZ*5.5f};
        p.radius=0.045f;
        spikeProjectiles_.push_back(p);
        ambientMusic_.triggerEffect(0);
        handShotCooldown_[i]=0.90f;
#ifdef __ANDROID__
        __android_log_print(ANDROID_LOG_INFO,"VoxenBlast",
            "FIRED hand=%zu mode=%s facing=%.2f elevation=%.2f total=%zu",
            i,(indexFire&&!firing)?"index":"palm",facing,shotY,spikeProjectiles_.size());
#endif
    }
    for(auto& e:spikeImpacts_)e.age+=dt;
    spikeImpacts_.erase(std::remove_if(spikeImpacts_.begin(),spikeImpacts_.end(),
        [](const SpikeImpact& e){return e.age>(e.explosion?0.5f:0.20f);}),spikeImpacts_.end());
    // Segment/sphere sweep avoids tunneling through small moving Voxens.
    for(auto& p:spikeProjectiles_) {
        if(p.age>=2.5f)continue;
        const auto start=p.position;
        std::array<float,3> displacement{};
        for(int k=0;k<3;++k) {
            displacement[k]=p.velocity[k]*dt;
            p.position[k]+=displacement[k];
        }
        p.age+=dt;
        const float len2=displacement[0]*displacement[0]+displacement[1]*displacement[1]+displacement[2]*displacement[2];
        for(auto it=voxens_.begin();it!=voxens_.end();++it) {
            const auto& v=*it;
            float t=0.f;
            if(len2>1e-8f) {
                float dot=0.f;
                for(int k=0;k<3;++k)dot+=(v.position[k]-start[k])*displacement[k];
                t=std::clamp(dot/len2,0.f,1.f);
            }
            float d2=0.f;
            for(int k=0;k<3;++k) {
                const float delta=v.position[k]-(start[k]+t*displacement[k]);
                d2+=delta*delta;
            }
            const float radius=p.radius+0.5f*v.scale;
            if(d2>radius*radius)continue;
            const bool lastSize=v.scale<=0.1801f;
            spikeImpacts_.push_back({v.position,0.f,std::max(0.12f,v.scale*1.3f),lastSize});
            ambientMusic_.triggerEffect(lastSize?2:1);
            if(lastSize) {
                voxens_.erase(it);
                // Only a projectile's last kill triggers automatic scene exit.
                // Keep the final explosion visible before returning to Gallery.
                if(voxens_.empty() && victoryExitAt_.time_since_epoch().count()==0) {
                    victoryExitAt_=std::chrono::steady_clock::now()+
                        std::chrono::milliseconds(1150);
#ifdef __ANDROID__
                    __android_log_print(ANDROID_LOG_INFO,"VoxenBlast",
                        "VICTORY last Voxen destroyed, white wipe then gallery in 1150ms");
#endif
                }
            } else {
                it->scale=std::max(0.18f,it->scale*0.72f);
                it->lodLevel=-1;
            }
            p.age=3.f; // One orb damages exactly one Voxen.
            break;
        }
    }
    spikeProjectiles_.erase(std::remove_if(spikeProjectiles_.begin(),spikeProjectiles_.end(),
        [](const SpikeProjectile& p){return p.age>=2.5f;}),spikeProjectiles_.end());
}

// Fixed-step, world-space sphere proxy physics. One update per stereo frame.
// The procedural surface deformation stays entirely in the Vulkan shaders.
void XrSwapchainRenderer::advanceVoxenPhysics(float dt, bool gravity, float bounce,
    int mode, float swarmRadius, float swarmStrength, float swarmSeparation, bool collideRoomMesh) {
    constexpr float kMaxSpeed=4.f;
    std::vector<size_t> active;
    for(size_t i=0;i<voxens_.size();++i)
        if(voxens_[i].preset<20 && voxens_[i].motionEnabled)active.push_back(i);
    if(active.empty())return;
#ifdef VOXEN_WITH_IMGUI
    if(mode==2) {
        // Orbital motion follows the current headset position, no room collisions.
        const float radius=std::clamp(imguiCarousel_.orbitRadius,0.4f,5.f);
        const float angularSpeed=std::clamp(imguiCarousel_.orbitSpeed,0.1f,3.f);
        orbitPhase_+=dt*angularSpeed;
        for(size_t i=0;i<voxens_.size();++i) {
            const float phase=orbitPhase_+6.2831853f*float(i)/float(std::max(size_t(1),voxens_.size()));
            const float co=std::cos(phase),si=std::sin(phase);
            auto& v=voxens_[i];
            if(v.preset>=20 || !v.motionEnabled)continue;
            if(imguiCarousel_.orbitRandomAxis) {
                // Deterministic per-object tilted plane (constant over time).
                const float tilt=0.35f+0.95f*std::sin(float(i+1)*2.399963f);
                const float az=float(i+1)*2.399963f;
                const float ct=std::cos(tilt),st=std::sin(tilt);
                const float ca=std::cos(az),sa=std::sin(az);
                v.position={viewerPosition_[0]+radius*(co*ca-si*sa*ct),
                            viewerPosition_[1]+radius*si*st,
                            viewerPosition_[2]+radius*(co*sa+si*ca*ct)};
            } else {
                v.position={viewerPosition_[0]+radius*co,
                            viewerPosition_[1],
                            viewerPosition_[2]+radius*si};
            }
            v.velocity={0.f,0.f,0.f};
        }
        return;
    }
#endif
    if(mode==1 && active.size()>1){
        // Snapshot neighbor state: steering is independent of iteration order.
        std::vector<std::array<float,3>> acceleration(voxens_.size());
        const float radius2=swarmRadius*swarmRadius;
        const float cellSize=std::max(swarmRadius,0.001f);
        auto cell=[&](size_t i){
            std::array<int,3> key{};
            for(int k=0;k<3;++k)key[k]=static_cast<int>(std::floor(voxens_[i].position[k]/cellSize));
            return key;
        };
        std::map<std::array<int,3>,std::vector<size_t>> grid;
        for(size_t i:active)grid[cell(i)].push_back(i);
        for(size_t i:active){
            std::array<float,3> cohesion{}, alignment{}, separation{};
            int count=0;
            const auto key=cell(i);
            for(int x=-1;x<=1;++x)for(int y=-1;y<=1;++y)for(int z=-1;z<=1;++z){
                const auto it=grid.find({key[0]+x,key[1]+y,key[2]+z});
                if(it==grid.end())continue;
                for(size_t j:it->second){
                if(i==j)continue;
                float delta[3];
                for(int k=0;k<3;++k)delta[k]=voxens_[j].position[k]-voxens_[i].position[k];
                const float d2=delta[0]*delta[0]+delta[1]*delta[1]+delta[2]*delta[2];
                if(d2<1e-8f || d2>radius2)continue;
                ++count;
                for(int k=0;k<3;++k){
                    cohesion[k]+=delta[k];
                    alignment[k]+=voxens_[j].velocity[k]-voxens_[i].velocity[k];
                    separation[k]-=delta[k]/std::max(d2,0.015f);
                }
            }
            }
            if(count){
                const float inv=1.f/static_cast<float>(count);
                for(int k=0;k<3;++k){
                    acceleration[i][k]=swarmStrength*(0.85f*cohesion[k]*inv+
                        0.65f*alignment[k]*inv+
                        0.09f*swarmSeparation*separation[k]*inv);
                }
            }
        }
        for(size_t i:active){
            for(int k=0;k<3;++k){
                voxens_[i].velocity[k]+=std::clamp(acceleration[i][k],-5.f,5.f)*dt;
                voxens_[i].velocity[k]*=1.f-0.12f*dt;
            }
        }
    }
    for(auto& v:voxens_){
        if(v.preset>=20)continue; // Retired emitters and Smoke strokes are static scene content.
        if(!v.motionEnabled)continue;
        if(gravity) v.velocity[1]-=9.81f*dt;
        for(int k=0;k<3;++k){
            v.velocity[k]=std::clamp(v.velocity[k],-kMaxSpeed,kMaxSpeed);
            v.position[k]+=v.velocity[k]*dt;
        }
        const float radius=std::max(0.025f,v.scale*0.5f);
        // Hand collision proxies: one palm sphere and three capsules per finger.
        // All tests run on the CPU physics step; no hand mesh GPU readback.
        // Only interact with hands inside a scene entered from Gallery.
        // Gallery overview and Edit mode never activate hand collisions.
        if(immersiveSceneActive_ && !editingMode()) {
            constexpr float palmRadius=0.085f;
            constexpr std::array<std::array<int,4>,5> fingerChains{{
                {{XR_HAND_JOINT_THUMB_METACARPAL_EXT,XR_HAND_JOINT_THUMB_PROXIMAL_EXT,
                  XR_HAND_JOINT_THUMB_DISTAL_EXT,XR_HAND_JOINT_THUMB_TIP_EXT}},
                {{XR_HAND_JOINT_INDEX_PROXIMAL_EXT,XR_HAND_JOINT_INDEX_INTERMEDIATE_EXT,
                  XR_HAND_JOINT_INDEX_DISTAL_EXT,XR_HAND_JOINT_INDEX_TIP_EXT}},
                {{XR_HAND_JOINT_MIDDLE_PROXIMAL_EXT,XR_HAND_JOINT_MIDDLE_INTERMEDIATE_EXT,
                  XR_HAND_JOINT_MIDDLE_DISTAL_EXT,XR_HAND_JOINT_MIDDLE_TIP_EXT}},
                {{XR_HAND_JOINT_RING_PROXIMAL_EXT,XR_HAND_JOINT_RING_INTERMEDIATE_EXT,
                  XR_HAND_JOINT_RING_DISTAL_EXT,XR_HAND_JOINT_RING_TIP_EXT}},
                {{XR_HAND_JOINT_LITTLE_PROXIMAL_EXT,XR_HAND_JOINT_LITTLE_INTERMEDIATE_EXT,
                  XR_HAND_JOINT_LITTLE_DISTAL_EXT,XR_HAND_JOINT_LITTLE_TIP_EXT}}
            }};
            auto resolveHandContact=[&](const XrVector3f& closest,float proxyRadius,
                                         const XrVector3f& handVelocity) {
                float dx=v.position[0]-closest.x;
                float dy=v.position[1]-closest.y;
                float dz=v.position[2]-closest.z;
                const float minDistance=radius+proxyRadius;
                const float d2=dx*dx+dy*dy+dz*dz;
                if(d2>=minDistance*minDistance)return;
                const float distance=std::sqrt(d2);
                const float nx=distance>1e-5f?dx/distance:0.f;
                const float ny=distance>1e-5f?dy/distance:1.f;
                const float nz=distance>1e-5f?dz/distance:0.f;
                v.position[0]=closest.x+nx*minDistance;
                v.position[1]=closest.y+ny*minDistance;
                v.position[2]=closest.z+nz*minDistance;
                const float relativeNormalSpeed=
                    (v.velocity[0]-handVelocity.x)*nx+
                    (v.velocity[1]-handVelocity.y)*ny+
                    (v.velocity[2]-handVelocity.z)*nz;
                if(relativeNormalSpeed<0.f) {
                    const float impulse=(1.f+std::clamp(bounce,0.f,1.f))*relativeNormalSpeed;
                    v.velocity[0]-=impulse*nx;
                    v.velocity[1]-=impulse*ny;
                    v.velocity[2]-=impulse*nz;
                    const float speed=std::sqrt(v.velocity[0]*v.velocity[0]+
                                                v.velocity[1]*v.velocity[1]+
                                                v.velocity[2]*v.velocity[2]);
                    if(speed>kMaxSpeed) {
                        const float factor=kMaxSpeed/speed;
                        for(float& component:v.velocity)component*=factor;
                    }
                }
            };
            for(const auto& hand:holographicHands_) {
                if(!hand.tracked)continue;
                resolveHandContact(hand.joints[XR_HAND_JOINT_PALM_EXT],
                                   palmRadius,hand.palmVelocity);
                for(const auto& chain:fingerChains) {
                    for(int segment=0;segment<3;++segment) {
                        const int ai=chain[segment],bi=chain[segment+1];
                        const XrVector3f a=hand.joints[ai],b=hand.joints[bi];
                        const float abx=b.x-a.x,aby=b.y-a.y,abz=b.z-a.z;
                        const float lengthSquared=abx*abx+aby*aby+abz*abz;
                        if(lengthSquared<1e-7f)continue;
                        const float t=std::clamp(
                            ((v.position[0]-a.x)*abx+(v.position[1]-a.y)*aby+
                             (v.position[2]-a.z)*abz)/lengthSquared,0.f,1.f);
                        const XrVector3f nearest{a.x+t*abx,a.y+t*aby,a.z+t*abz};
                        const float capsuleRadius=std::clamp(
                            std::max(hand.radii[ai],hand.radii[bi]),0.009f,0.022f);
                        resolveHandContact(nearest,capsuleRadius,hand.palmVelocity);
                    }
                }
            }
        }
        if(hasTrackedFloor_ && v.position[1]-radius<trackedFloorY_){
            v.position[1]=trackedFloorY_+radius;
            if(v.velocity[1]<0.f) v.velocity[1]=-v.velocity[1]*bounce;
            if(gravity && std::fabs(v.velocity[1])<0.07f) v.velocity[1]=0.f;
        }
    }
    if(collideRoomMesh && !roomCollisionTriangles_.empty()){
        // Sphere against actual scene triangles (closest point on triangle).
        // Broad-phase AABB avoids expensive closest-point tests for distant faces.
        auto sub=[](const std::array<float,3>& a,const std::array<float,3>& b){
            return std::array<float,3>{a[0]-b[0],a[1]-b[1],a[2]-b[2]};};
        auto dot=[](const std::array<float,3>& a,const std::array<float,3>& b){
            return a[0]*b[0]+a[1]*b[1]+a[2]*b[2];};
        auto closest=[&](const std::array<float,3>& p,const CollisionTriangle& t){
            const auto ab=sub(t.b,t.a),ac=sub(t.c,t.a),ap=sub(p,t.a);
            const float d1=dot(ab,ap),d2=dot(ac,ap);
            if(d1<=0.f&&d2<=0.f)return t.a;
            const auto bp=sub(p,t.b);
            const float d3=dot(ab,bp),d4=dot(ac,bp);
            if(d3>=0.f&&d4<=d3)return t.b;
            const float vc=d1*d4-d3*d2;
            if(vc<=0.f&&d1>=0.f&&d3<=0.f){
                const float v=d1/(d1-d3);
                return std::array<float,3>{t.a[0]+v*ab[0],t.a[1]+v*ab[1],t.a[2]+v*ab[2]};}
            const auto cp=sub(p,t.c);
            const float d5=dot(ab,cp),d6=dot(ac,cp);
            if(d6>=0.f&&d5<=d6)return t.c;
            const float vb=d5*d2-d1*d6;
            if(vb<=0.f&&d2>=0.f&&d6<=0.f){
                const float w=d2/(d2-d6);
                return std::array<float,3>{t.a[0]+w*ac[0],t.a[1]+w*ac[1],t.a[2]+w*ac[2]};}
            const float va=d3*d6-d5*d4;
            if(va<=0.f&&(d4-d3)>=0.f&&(d5-d6)>=0.f){
                const auto bc=sub(t.c,t.b);
                const float w=(d4-d3)/((d4-d3)+(d5-d6));
                return std::array<float,3>{t.b[0]+w*bc[0],t.b[1]+w*bc[1],t.b[2]+w*bc[2]};}
            const float denom=va+vb+vc;
            if(std::fabs(denom)<1e-10f)return t.a;
            const float inv=1.f/denom,v=vb*inv,w=vc*inv;
            return std::array<float,3>{t.a[0]+v*ab[0]+w*ac[0],
                t.a[1]+v*ab[1]+w*ac[1],t.a[2]+v*ab[2]+w*ac[2]};
        };
        for(size_t i:active){
            auto& v=voxens_[i];
            const float radius=std::max(0.025f,v.scale*0.5f);
            std::vector<uint32_t> candidates;
            std::array<int,3> lo{},hi{};
            for(int k=0;k<3;++k){
                lo[k]=static_cast<int>(std::floor((v.position[k]-radius)/0.5f));
                hi[k]=static_cast<int>(std::floor((v.position[k]+radius)/0.5f));
            }
            for(int x=lo[0];x<=hi[0];++x)
                for(int y=lo[1];y<=hi[1];++y)
                    for(int z=lo[2];z<=hi[2];++z){
                        auto it=roomCollisionGrid_.find({x,y,z});
                        if(it!=roomCollisionGrid_.end())
                            candidates.insert(candidates.end(),it->second.begin(),it->second.end());
                    }
            std::sort(candidates.begin(),candidates.end());
            candidates.erase(std::unique(candidates.begin(),candidates.end()),candidates.end());
            for(uint32_t triangleIndex:candidates){
                const auto& t=roomCollisionTriangles_[triangleIndex];
                // Only horizontal faces sufficiently above the calibrated floor are ceilings.
                const float abx=t.b[0]-t.a[0],aby=t.b[1]-t.a[1],abz=t.b[2]-t.a[2];
                const float acx=t.c[0]-t.a[0],acy=t.c[1]-t.a[1],acz=t.c[2]-t.a[2];
                const float nx=aby*acz-abz*acy,ny=abz*acx-abx*acz,nz=abx*acy-aby*acx;
                const float norm2=nx*nx+ny*ny+nz*nz;
                if(ny*ny>=0.75f*norm2 &&
                   (!hasTrackedFloor_ || std::min({t.a[1],t.b[1],t.c[1]})<trackedFloorY_+1.8f))
                    continue;
                bool distant=false;
                for(int k=0;k<3;++k){
                    const float lo=std::min({t.a[k],t.b[k],t.c[k]})-radius;
                    const float hi=std::max({t.a[k],t.b[k],t.c[k]})+radius;
                    if(v.position[k]<lo||v.position[k]>hi){distant=true;break;}
                }
                if(distant)continue;
                const auto p=closest(v.position,t);
                auto delta=sub(v.position,p);
                float d2=dot(delta,delta);
                if(d2>=radius*radius)continue;
                const float d=std::sqrt(d2);
                if(d<1e-6f){
                    const auto ab=sub(t.b,t.a),ac=sub(t.c,t.a);
                    delta={ab[1]*ac[2]-ab[2]*ac[1],
                           ab[2]*ac[0]-ab[0]*ac[2],
                           ab[0]*ac[1]-ab[1]*ac[0]};
                    const float length=std::sqrt(dot(delta,delta));
                    if(length<1e-7f)continue;
                    for(float& x:delta)x/=length;
                    if(dot(delta,v.velocity)>0.f)for(float& x:delta)x=-x;
                }else for(float& x:delta)x/=d;
                for(int k=0;k<3;++k)v.position[k]+=delta[k]*(radius-d+0.001f);
                const float vn=dot(v.velocity,delta);
                if(vn<0.f)for(int k=0;k<3;++k)v.velocity[k]-=(1.f+bounce)*vn*delta[k];
            }
        }
    }
    // Only dynamic solid objects participate; brush samples are not rigid bodies.
    for(size_t ai=0;ai<active.size();++ai){
        const size_t i=active[ai];
        for(size_t aj=ai+1;aj<active.size();++aj){
            const size_t j=active[aj];
            auto& a=voxens_[i]; auto& b=voxens_[j];
            const float radius=0.5f*(a.scale+b.scale);
            const float dx=b.position[0]-a.position[0];
            const float dy=b.position[1]-a.position[1];
            const float dz=b.position[2]-a.position[2];
            const float dist2=dx*dx+dy*dy+dz*dz;
            if(dist2>=radius*radius) continue;
            const float dist=std::sqrt(dist2);
            const float nx=dist>1e-5f?dx/dist:1.f;
            const float ny=dist>1e-5f?dy/dist:0.f;
            const float nz=dist>1e-5f?dz/dist:0.f;
            const float penetration=radius-dist;
            const float normal[3]={nx,ny,nz};
            for(int k=0;k<3;++k){
                a.position[k]-=normal[k]*penetration*0.5f;
                b.position[k]+=normal[k]*penetration*0.5f;
            }
            const float relative=(b.velocity[0]-a.velocity[0])*nx+
                (b.velocity[1]-a.velocity[1])*ny+(b.velocity[2]-a.velocity[2])*nz;
            if(relative<0.f){
                const float impulse=-(1.f+bounce)*relative*0.5f; // equal masses
                for(int k=0;k<3;++k){
                    a.velocity[k]-=impulse*normal[k];
                    b.velocity[k]+=impulse*normal[k];
                }
            }
        }
    }
}

void XrSwapchainRenderer::render(
    const std::array<XrView, 2>& views,
    std::array<XrCompositionLayerProjectionView, 2>& projectionViews) {
    framePerf={};
    const auto frameStart=PerfClock::now();
#ifdef VOXEN_WITH_IMGUI
    if (ImGui::GetCurrentContext() != nullptr) {
        const auto now=std::chrono::steady_clock::now();
        const float dt=lastUiFrame_.time_since_epoch().count() == 0
            ? 1.f/72.f
            : std::clamp(std::chrono::duration<float>(now-lastUiFrame_).count(),1.f/240.f,0.1f);
        lastUiFrame_=now;
        auto& io=ImGui::GetIO();
        io.DeltaTime=dt;
        // Project the right-hand aim ray to the same left-controller panel
        // transform used by the stereo pass.
        bool aiming=false;
        float cursorX=0.f,cursorY=0.f;
        if(imguiCarousel_.visible && controllerTracked_[0] && controllerTracked_[1]) {
            const auto& cp=controllerPoses_[0].position;
            const auto& eye=views[0].pose.position;
            float px=cp.x,py=cp.y+0.29f,pz=cp.z;
            const float dx=px-eye.x,dz=pz-eye.z;
            const float distance=std::sqrt(dx*dx+dz*dz);
            if(distance<0.70f) {
                const auto& q=views[0].pose.orientation;
                const float fx=-2.f*(q.x*q.z+q.w*q.y);
                const float fz=-(1.f-2.f*(q.x*q.x+q.y*q.y));
                const float inv=distance>0.05f?1.f/distance:0.f;
                px=eye.x+(inv>0?dx*inv:fx)*0.70f;
                pz=eye.z+(inv>0?dz*inv:fz)*0.70f;
            }
            const float yaw=std::atan2(eye.x-px,eye.z-pz);
            XrPosef panel{};
            panel.position={px,py,pz};
            panel.orientation={0.f,std::sin(yaw*0.5f),0.f,std::cos(yaw*0.5f)};
            auto hit=voxen::ui::rayToPanel(controllerPoses_[1],panel,0.44f,0.44f*672.f/512.f);
            if(hit.valid) {
                aiming=true;
                panelHitDistance_=hit.distance;
                cursorX=hit.u*512.f;cursorY=hit.v*672.f;
                io.AddMousePosEvent(cursorX,cursorY);
            }
        }
        if(!aiming) io.AddMousePosEvent(-FLT_MAX,-FLT_MAX);
        io.AddMouseButtonEvent(0,aiming && uiTrigger_[1]);
        panelAimed_=aiming;
        if (!aiming) panelHitDistance_=0.0f;
        if(nativeMenuPage_>=4)nativeMenuPage_=0; // Remap legacy GLB page to Voxens.
        imguiCarousel_.page=nativeMenuPage_;
        imguiCarousel_.gpuMs=lastGpuMs_;
        imguiCarousel_.gpuAvailable=gpuTimingAvailable() && completedGpuSamples_>0;
        ImGui_ImplVulkan_NewFrame();
        ImGui::NewFrame();
        imguiCarousel_.voxenCount=static_cast<int>(voxens_.size());
        imguiCarousel_.musicReady=ambientMusic_.ready();
#ifdef VOXEN_WITH_GLB_IMPORT
        // Refresh external media catalogs automatically, without a UI rescan.
        // Throttle filesystem scans to avoid doing I/O on every XR frame.
        static auto lastMediaScan=std::chrono::steady_clock::time_point{};
        const auto scanNow=std::chrono::steady_clock::now();
        if(scanNow-lastMediaScan>=std::chrono::seconds(3)) {
            lastMediaScan=scanNow;
            rescanPanoramaAssets();
#ifdef VOXEN_WITH_GLB_IMPORT
            rescanGlbAssets();
#endif
#ifdef __ANDROID__
            const auto previousIndex=imguiCarousel_.videoSelected;
            const auto previousName=previousIndex>=0 &&
                static_cast<std::size_t>(previousIndex)<imguiCarousel_.videoFiles.size()
                ? imguiCarousel_.videoFiles[previousIndex] : std::string{};
            imguiCarousel_.videoFiles=scanVideoFiles();
            const auto found=std::find(imguiCarousel_.videoFiles.begin(),
                imguiCarousel_.videoFiles.end(),previousName);
            imguiCarousel_.videoSelected=found==imguiCarousel_.videoFiles.end()
                ? -1 : static_cast<int>(found-imguiCarousel_.videoFiles.begin());
#endif
        }
        imguiCarousel_.glbFiles=glbAssetNames_;
        if(imguiCarousel_.glbPreviewRequest && !glbAssetPaths_.empty() && imguiCarousel_.glbSelected>=0 &&
           static_cast<size_t>(imguiCarousel_.glbSelected)<glbAssetPaths_.size()) {
            imguiCarousel_.glbPreviewRequest=false;
            if(loadDemoGlb(glbAssetPaths_[imguiCarousel_.glbSelected])) {
                glbLoadedSelection_=imguiCarousel_.glbSelected;
                glbScale_=0.1f;
                glbPreview_=true;
                glbPlaced_=false;
                imguiCarousel_.voxenPaintEnabled=false;
                imguiCarousel_.glbStatus="Preview active: aim then trigger; right stick left/right changes size";
            } else {
                glbLoadedSelection_=-1;
                glbPreview_=false;
                imguiCarousel_.glbStatus="GLB load failed";
            }
        }
#endif
        if(imguiCarousel_.panoramaRescanRequest) {
            imguiCarousel_.panoramaRescanRequest=false;
            rescanPanoramaAssets();
        }
        imguiCarousel_.panoramaFiles=panoramaNames_;
#ifdef VOXEN_WITH_GLB_IMPORT
        // Sequential async decode; each filename owns a persistent Vulkan texture.
        // Never change a descriptor while another portal is rendering with it.
        if(galleryPictureDecodeFuture_.valid() &&
           galleryPictureDecodeFuture_.wait_for(std::chrono::seconds(0))==
               std::future_status::ready) {
            const std::string completed=galleryPictureRequestedFilename_;
            try {
                auto decoded=galleryPictureDecodeFuture_.get();
                (void)loadGalleryPictureGpu(completed,std::move(decoded));
            } catch(...) {
#ifdef __ANDROID__
                __android_log_print(ANDROID_LOG_WARN,"VoxenGallery",
                                    "Portal picture decode failed: %s",completed.c_str());
#endif
            }
            galleryPictureRequestedFilename_.clear();
        }
        if(portalManager_ &&
           !galleryPictureDecodeFuture_.valid()) {
            const auto portals=portalManager_->visible();
            // Release textures no longer referenced by any visible portal.
            // GPU commands may still reference them, so synchronize before freeing.
            bool stale=false;
            for(const auto& entry:galleryPictureCache_) {
                const bool used=std::any_of(portals.begin(),portals.end(),
                    [&](const voxen::gallery::VisiblePortal& p) {
                        return p.surface.kind==voxen::gallery::PortalSurfaceKind::Picture &&
                               p.surface.pictureFilename==entry.first;
                    }) || std::any_of(imguiCarousel_.mediaEditor.assignments().begin(),
                        imguiCarousel_.mediaEditor.assignments().end(),
                    [&](const auto& item){return item.second.kind==1 && item.second.filename==entry.first;}) ||
                    (imguiCarousel_.mediaPlacementEnabled &&
                     imguiCarousel_.mediaToolKind==1 &&
                     imguiCarousel_.mediaToolFilename==entry.first);
                if(!used && !std::any_of(freeMedia_.begin(),freeMedia_.end(),
                    [&](const auto& item){return item.kind==1 && item.filename==entry.first;}))
                    {stale=true;break;}
            }
            if(stale) {
                vkDeviceWaitIdle(device_);
                for(auto it=galleryPictureCache_.begin();it!=galleryPictureCache_.end();) {
                    const bool used=std::any_of(portals.begin(),portals.end(),
                        [&](const voxen::gallery::VisiblePortal& p) {
                            return p.surface.kind==voxen::gallery::PortalSurfaceKind::Picture &&
                                   p.surface.pictureFilename==it->first;
                        }) || std::any_of(imguiCarousel_.mediaEditor.assignments().begin(),
                            imguiCarousel_.mediaEditor.assignments().end(),
                        [&](const auto& item){return item.second.kind==1 && item.second.filename==it->first;});
                    const auto& drag=imguiCarousel_.mediaDrag;
                    if(used || (imguiCarousel_.mediaPlacementEnabled &&
                       imguiCarousel_.mediaToolKind==1 &&
                       imguiCarousel_.mediaToolFilename==it->first) ||
                       std::any_of(freeMedia_.begin(),freeMedia_.end(),
                           [&](const auto& item){return item.kind==1 && item.filename==it->first;}))
                       {++it;continue;}
                    auto& tex=it->second.texture;
                    if(tex.sampler)vkDestroySampler(device_,tex.sampler,nullptr);
                    if(tex.view)vkDestroyImageView(device_,tex.view,nullptr);
                    if(tex.image)vkDestroyImage(device_,tex.image,nullptr);
                    if(tex.memory)vkFreeMemory(device_,tex.memory,nullptr);
                    if(it->second.pool)vkDestroyDescriptorPool(device_,it->second.pool,nullptr);
                    it=galleryPictureCache_.erase(it);
                }
            }
            // Load all distinct gallery pictures, not only the selected portal.
            for(const auto& portal:portals) {
                if(portal.surface.kind!=voxen::gallery::PortalSurfaceKind::Picture ||
                   portal.surface.pictureFilename.empty() ||
                   galleryPictureCache_.count(portal.surface.pictureFilename))continue;
                const auto it=std::find(panoramaNames_.begin(),panoramaNames_.end(),
                                        portal.surface.pictureFilename);
                if(it==panoramaNames_.end())continue;
                galleryPictureRequestedFilename_=portal.surface.pictureFilename;
                const auto file=panoramaRoot_/galleryPictureRequestedFilename_;
                VkPhysicalDeviceProperties props{};
                vkGetPhysicalDeviceProperties(physicalDevice_,&props);
                // Portal cylinders need less resolution than immersive panoramas.
                const int limit=static_cast<int>(std::min(props.limits.maxImageDimension2D,1024u));
                galleryPictureDecodeFuture_=std::async(std::launch::async,[file,limit] {
                    return decodePanoramaImage(file,limit,8ull*1024ull*1024ull);
                });
                break;
            }
            if(!galleryPictureDecodeFuture_.valid()) {
                const auto& drag=imguiCarousel_.mediaDrag;
                if(imguiCarousel_.mediaPlacementEnabled && imguiCarousel_.mediaToolKind==1 &&
                   !imguiCarousel_.mediaToolFilename.empty() &&
                   !galleryPictureCache_.count(imguiCarousel_.mediaToolFilename) &&
                   std::find(panoramaNames_.begin(),panoramaNames_.end(),imguiCarousel_.mediaToolFilename)!=panoramaNames_.end()) {
                    galleryPictureRequestedFilename_=imguiCarousel_.mediaToolFilename;
                    const auto file=panoramaRoot_/galleryPictureRequestedFilename_;
                    VkPhysicalDeviceProperties props{};
                    vkGetPhysicalDeviceProperties(physicalDevice_,&props);
                    const int limit=static_cast<int>(std::min(props.limits.maxImageDimension2D,1024u));
                    galleryPictureDecodeFuture_=std::async(std::launch::async,[file,limit] {
                        return decodePanoramaImage(file,limit,8ull*1024ull*1024ull);
                    });
                }
            }
            if(!galleryPictureDecodeFuture_.valid()) {
                for(const auto& item:freeMedia_) {
                    if(item.kind!=1 || item.filename.empty() ||
                       galleryPictureCache_.count(item.filename))continue;
                    if(std::find(panoramaNames_.begin(),panoramaNames_.end(),item.filename)==panoramaNames_.end())continue;
                    galleryPictureRequestedFilename_=item.filename;
                    const auto file=panoramaRoot_/item.filename;
                    VkPhysicalDeviceProperties props{};
                    vkGetPhysicalDeviceProperties(physicalDevice_,&props);
                    const int limit=static_cast<int>(std::min(props.limits.maxImageDimension2D,1024u));
                    galleryPictureDecodeFuture_=std::async(std::launch::async,[file,limit] {
                        return decodePanoramaImage(file,limit,8ull*1024ull*1024ull);
                    });
                    break;
                }
            }
            if(!galleryPictureDecodeFuture_.valid()) {
                for(const auto& [uuid,media]:imguiCarousel_.mediaEditor.assignments()) {
                    if(media.kind!=1 || media.filename.empty() ||
                       galleryPictureCache_.count(media.filename))continue;
                    if(std::find(panoramaNames_.begin(),panoramaNames_.end(),media.filename)==panoramaNames_.end())
                        continue;
                    galleryPictureRequestedFilename_=media.filename;
                    const auto file=panoramaRoot_/media.filename;
                    VkPhysicalDeviceProperties props{};
                    vkGetPhysicalDeviceProperties(physicalDevice_,&props);
                    const int limit=static_cast<int>(std::min(props.limits.maxImageDimension2D,1024u));
                    galleryPictureDecodeFuture_=std::async(std::launch::async,[file,limit] {
                        return decodePanoramaImage(file,limit,8ull*1024ull*1024ull);
                    });
                    break;
                }
            }
        }
#endif
        if(imguiCarousel_.panoramaSlideshow && imguiCarousel_.backgroundSourceKind==1 &&
           imguiCarousel_.panoramaSelected<0 && !panoramaNames_.empty())
            imguiCarousel_.panoramaSelected=0;
#ifdef VOXEN_WITH_GLB_IMPORT
        // Never decode/downscale on the XR render thread. A single worker
        // decodes at a time; rapid selection changes discard stale results.
        if(panoramaDecodeFuture_.valid() &&
           panoramaDecodeFuture_.wait_for(std::chrono::seconds(0))==std::future_status::ready) {
            try {
                auto decoded=panoramaDecodeFuture_.get();
                if(panoramaDecodeIndex_==imguiCarousel_.panoramaSelected &&
                   panoramaDecodeIndex_>=0) {
                    if(loadPanoramaGpu(std::move(decoded))) {
                        panoramaFadeStart_=std::chrono::steady_clock::now();
                        // Slideshow switches should not fade from pure white.
                        // Show the decoded image immediately instead of flashing white;
                        // a real two-texture crossfade requires retaining both GPU textures.
                        panoramaFadeActive_=true;
                        imguiCarousel_.panoramaStatus="Panorama ready";
                        panoramaSlideReadyAt_=std::chrono::steady_clock::now();
                        panoramaSlideReadyIndex_=panoramaDecodeIndex_;
                    } else imguiCarousel_.panoramaStatus="Panorama GPU upload failed";
                }
            } catch(const std::exception& error) {
                if(panoramaDecodeIndex_==imguiCarousel_.panoramaSelected)
                    imguiCarousel_.panoramaStatus=error.what();
            }
            panoramaDecodeIndex_=-1;
        }
#endif
        if(imguiCarousel_.panoramaSelected!=panoramaDecodedSelection_) {
            panoramaDecodedSelection_=imguiCarousel_.panoramaSelected;
            panoramaSlideReadyIndex_=-1;
#ifdef VOXEN_WITH_GLB_IMPORT
            // Keep the displayed panorama while the next image decodes.
            // Only release when the panorama is explicitly deselected.
            if(panoramaDecodedSelection_<0) {
                panoramaFadeActive_=false;
                if(device_)vkDeviceWaitIdle(device_);
                releasePanoramaGpu();
            }
            imguiCarousel_.panoramaStatus=panoramaDecodedSelection_<0
                ? std::string{} : "Loading panorama in background...";
#endif
        }
#ifdef VOXEN_WITH_GLB_IMPORT
        const int selected=imguiCarousel_.panoramaSelected;
        if(selected>=0 && static_cast<std::size_t>(selected)<panoramaNames_.size() &&
           !panoramaDecodeFuture_.valid() &&
           panoramaDecodeIndex_<0 &&
           imguiCarousel_.panoramaStatus=="Loading panorama in background...") {
            const auto file=panoramaRoot_/panoramaNames_[selected];
            VkPhysicalDeviceProperties props{};
            vkGetPhysicalDeviceProperties(physicalDevice_,&props);
            const int limit=static_cast<int>(std::min(props.limits.maxImageDimension2D,8192u));
            panoramaDecodeIndex_=selected;
            panoramaDecodeFuture_=std::async(std::launch::async,[file,limit] {
                return decodePanoramaImage(file,limit,16ull*1024ull*1024ull);
            });
        }
        // Advance only after the current image has finished decoding/uploading.
        // This avoids cycling while a panorama is still loading and prevents
        // outdated asynchronous results from driving the slideshow.
        if(imguiCarousel_.panoramaSlideshow && imguiCarousel_.backgroundSourceKind==1 &&
           imguiCarousel_.backgroundTargetSurface==-1 && panoramaNames_.size()>1 &&
           panoramaTexture_.descriptor && !panoramaDecodeFuture_.valid() &&
           panoramaSlideReadyIndex_==imguiCarousel_.panoramaSelected &&
           std::chrono::duration<float>(std::chrono::steady_clock::now()-panoramaSlideReadyAt_).count()
                >=imguiCarousel_.panoramaSlideshowSeconds) {
            imguiCarousel_.panoramaSelected=(imguiCarousel_.panoramaSelected+1)%static_cast<int>(panoramaNames_.size());
            panoramaSlideReadyIndex_=-1;
        }
#endif
        // Expose only tracked, physically sized Meta scene planes to the UI.
        if(imguiCarousel_.applyMediaRequest) {
            imguiCarousel_.applyMediaRequest=false;
            imguiCarousel_.applyMediaStatus=
                "Surface mapping updated (single MP4 OpenXR plane supported).";
        }
        imguiCarousel_.detectedSurfaceIds.clear();
        imguiCarousel_.detectedSurfaceLabels.clear();
        imguiCarousel_.detectedSurfaceUuids.clear();
        for(const auto& surface : environmentSurfaces_.surfaces()) {
            if(!surface.tracked || surface.classification==voxen::scene::SurfaceClass::Unknown ||
               surface.halfExtents[0]<=0.05f || surface.halfExtents[1]<=0.05f) continue;
            const char* category=surface.classification==voxen::scene::SurfaceClass::Wall
                ? "Wall" : surface.classification==voxen::scene::SurfaceClass::Floor
                ? "Floor" : "Ceiling";
            imguiCarousel_.detectedSurfaceIds.push_back(surface.id);
            imguiCarousel_.detectedSurfaceUuids.push_back(surface.persistentUuid);
            imguiCarousel_.detectedSurfaceLabels.push_back(
                std::string(category)+" #"+std::to_string(surface.id)+" ("+
                std::to_string(int(surface.halfExtents[0]*2.f*100.f))+" x "+
                std::to_string(int(surface.halfExtents[1]*2.f*100.f))+" cm)");
        }
        if(!imguiCarousel_.selectedSurfaceUuid.empty() &&
            std::find(imguiCarousel_.detectedSurfaceUuids.begin(),
                      imguiCarousel_.detectedSurfaceUuids.end(),
                      imguiCarousel_.selectedSurfaceUuid)==imguiCarousel_.detectedSurfaceUuids.end())
            imguiCarousel_.selectedSurfaceUuid.clear();
        if(imguiCarousel_.backgroundTargetSurface>=0 &&
            std::find(imguiCarousel_.detectedSurfaceIds.begin(),
                      imguiCarousel_.detectedSurfaceIds.end(),
                      static_cast<std::uint64_t>(imguiCarousel_.backgroundTargetSurface))
                ==imguiCarousel_.detectedSurfaceIds.end())
            imguiCarousel_.backgroundTargetSurface=-1;
        const auto fft = mp3Library_.currentFeatures();
        const bool fftPlaying = imguiCarousel_.musicSource==1 && imguiCarousel_.musicPlaying;
        imguiCarousel_.audioReactiveReady = fftPlaying && mp3Library_.analysisReady();
        imguiCarousel_.audioReactiveRms = fftPlaying ? fft.rms : 0.f;
        imguiCarousel_.audioReactiveBass = fftPlaying ? fft.bass : 0.f;
        imguiCarousel_.audioReactiveMid = fftPlaying ? fft.mid : 0.f;
        imguiCarousel_.audioReactiveTreble = fftPlaying ? fft.treble : 0.f;
        imguiCarousel_.audioReactiveOnset = fftPlaying ? fft.onset : 0.f;
        imguiCarousel_.musicFiles=mp3Library_.titles();
        imguiCarousel_.musicError=mp3Library_.error();
        imguiCarousel_.savedSceneIds=sceneIds_;
        imguiCarousel_.savedSceneLabels=sceneLabels_;
        imguiCarousel_.sceneAnchorReady=portalManager_ && portalManager_->localized();
        imguiCarousel_.sceneImmersive=immersiveSceneActive_;
        imguiCarousel_.visiblePortalCount=visibleGalleryPortals().size();
        imguiCarousel_.scenePortalSelected=selectedPortalId_.has_value();
        // The saved-scenes selection owns the cylinder options: no second
        // selection gesture is required when there is a matching placement.
        if(portalManager_ && imguiCarousel_.selectedScene>=0 &&
           static_cast<std::size_t>(imguiCarousel_.selectedScene)<sceneIds_.size()) {
            const auto portals=portalManager_->visible();
            const auto& sceneId=sceneIds_[imguiCarousel_.selectedScene];
            const auto it=std::find_if(portals.begin(),portals.end(),
                [&](const voxen::gallery::VisiblePortal& p){return p.sceneId==sceneId;});
            if(it!=portals.end()) {
                selectedPortalId_=it->id;
                imguiCarousel_.scenePortalSelected=true;
                if(imguiCarousel_.scenePortalSettingsId!=it->id) {
                    imguiCarousel_.scenePortalSettingsId=it->id;
                    imguiCarousel_.sceneSurfaceKind=static_cast<int>(it->surface.kind);
                    imguiCarousel_.sceneProceduralMode=it->surface.proceduralShaderMode;
                    imguiCarousel_.scenePictureIndex=0;
                    for(std::size_t j=0;j<imguiCarousel_.panoramaFiles.size();++j)
                        if(imguiCarousel_.panoramaFiles[j]==it->surface.pictureFilename) {
                            imguiCarousel_.scenePictureIndex=static_cast<int>(j);
                            break;
                        }
                    imguiCarousel_.sceneAudioIndex=0;
                    for(std::size_t j=0;j<imguiCarousel_.musicFiles.size();++j)
                        if(imguiCarousel_.musicFiles[j]==it->audio.filename) {
                            imguiCarousel_.sceneAudioIndex=static_cast<int>(j)+1;
                            break;
                        }
#ifdef VOXEN_WITH_GLB_IMPORT
                    imguiCarousel_.sceneHeightAvailable=false;
                    imguiCarousel_.sceneHeightOffset=it->sceneHeightOffsetMeters;
                    if(sceneRepository_) {
                        const auto savedScene=sceneRepository_->loadScene(sceneId);
                        imguiCarousel_.sceneHeightAvailable=savedScene &&
                            savedScene->second.starts_with("GLB_SCENE_V1\n");
                    }
#endif
                    imguiCarousel_.sceneAudioRadius=it->audio.audibleRadiusMeters;
                    imguiCarousel_.sceneAudioGain=it->audio.gain;
                }
            } else {
                selectedPortalId_.reset();
                imguiCarousel_.scenePortalSelected=false;
            }
        } else {
            selectedPortalId_.reset();
            imguiCarousel_.scenePortalSelected=false;
        }
        voxen::ui::drawCarousel(imguiCarousel_);
        if(portalManager_ && selectedPortalId_) {
#ifdef VOXEN_WITH_GLB_IMPORT
            if(imguiCarousel_.sceneHeightApply) {
                imguiCarousel_.sceneHeightApply=false;
                const bool saved=imguiCarousel_.sceneHeightAvailable &&
                    portalManager_->setSceneHeight(*selectedPortalId_,
                        imguiCarousel_.sceneHeightOffset);
                imguiCarousel_.sceneStatus=saved
                    ?"Scene height saved in gallery (effective on next entry)"
                    :"Cannot save scene height";
            }
#endif
            if(imguiCarousel_.sceneSurfaceApply) {
                imguiCarousel_.sceneSurfaceApply=false;
                voxen::gallery::PortalSurface surface;
                surface.kind=static_cast<voxen::gallery::PortalSurfaceKind>(
                    std::clamp(imguiCarousel_.sceneSurfaceKind,0,2));
                surface.proceduralShaderMode=imguiCarousel_.sceneProceduralMode;
                if(surface.kind==voxen::gallery::PortalSurfaceKind::Picture &&
                   imguiCarousel_.scenePictureIndex>=0 &&
                   static_cast<std::size_t>(imguiCarousel_.scenePictureIndex)<imguiCarousel_.panoramaFiles.size())
                    surface.pictureFilename=imguiCarousel_.panoramaFiles[imguiCarousel_.scenePictureIndex];
                imguiCarousel_.sceneStatus=portalManager_->setSurface(*selectedPortalId_,surface)
                    ?"Cylinder surface saved":"Cannot save cylinder surface";
            }
            if(imguiCarousel_.sceneAudioApply) {
                imguiCarousel_.sceneAudioApply=false;
                voxen::gallery::PortalAudio audio;
                audio.audibleRadiusMeters=imguiCarousel_.sceneAudioRadius;
                audio.gain=imguiCarousel_.sceneAudioGain;
                const int idx=imguiCarousel_.sceneAudioIndex-1;
                if(idx>=0 && static_cast<std::size_t>(idx)<imguiCarousel_.musicFiles.size())
                    audio.filename=imguiCarousel_.musicFiles[idx];
                imguiCarousel_.sceneStatus=portalManager_->setAudio(*selectedPortalId_,audio)
                    ?"Cylinder audio saved":"Cannot save cylinder audio";
            }
        }
#ifdef VOXEN_WITH_GLB_IMPORT
        if(imguiCarousel_.voxenPaintEnabled && glbPreview_)glbPreview_=false;
#endif
        if(imguiCarousel_.sceneNew) {
            imguiCarousel_.sceneNew=false;
            if(imguiCarousel_.editMode && !immersiveSceneActive_) {
                voxens_.clear();
                placementHistory_.clear();
                smokePaintDirty_=true;
                editingSavedSceneId_.reset();
                lastVoxenValid_=false;
                physicsAccumulator_=0.f;
                imguiCarousel_.panoramaSelected=-1;
                imguiCarousel_.backgroundSourceKind=0;
                imguiCarousel_.videoSelected=-1;
                panoramaDecodedSelection_=-2;
                imguiCarousel_.liquidRoom=false;
                imguiCarousel_.wallShaderMode=0;
                imguiCarousel_.cycleWallShaders=false;
                imguiCarousel_.differentShaderPerSurface=false;
                imguiCarousel_.musicPlaying=false;
                imguiCarousel_.musicFile=-1;
                imguiCarousel_.motionEnabled=false;
                imguiCarousel_.sceneStatus="New empty scene; SAVE creates a new entry";
            }
        }
        if(imguiCarousel_.sceneSave) {
            imguiCarousel_.sceneSave=false;
            imguiCarousel_.sceneStatus=saveCurrentScene()?"Scene saved - DISPOSE available":"Save failed";
        }
        imguiCarousel_.savedSceneIds=sceneIds_;
        if(imguiCarousel_.sceneDelete) {
            imguiCarousel_.sceneDelete=false;
            const int index=imguiCarousel_.selectedScene;
            const bool valid=index>=0 &&
                static_cast<std::size_t>(index)<sceneIds_.size();
            const auto id=valid?sceneIds_[index]:voxen::gallery::SceneId{};
            imguiCarousel_.sceneStatus=valid && deleteSavedScene(id)?
                "Scene and its portals deleted":"Scene deletion failed";
            imguiCarousel_.savedSceneIds=sceneIds_;
            imguiCarousel_.savedSceneLabels=sceneLabels_;
        }
        if(imguiCarousel_.sceneEnter) {
            imguiCarousel_.sceneEnter=false;
            const int index=imguiCarousel_.selectedScene;
            imguiCarousel_.sceneStatus=index>=0 &&
                static_cast<std::size_t>(index)<sceneIds_.size() &&
                enterImmersiveScene(sceneIds_[index]) ?
                "Immersive scene entered":"Cannot enter scene";
        }
        if(imguiCarousel_.sceneLeave) {
            imguiCarousel_.sceneLeave=false;
            imguiCarousel_.sceneStatus=leaveImmersiveScene()?
                "Gallery restored (CPU scene instances released)":"Not in immersive mode";
        }
        if(imguiCarousel_.scenePlace) {
            imguiCarousel_.scenePlace=false;
            selectedSceneIndex_=imguiCarousel_.selectedScene;
            pendingGalleryFloorAction_=1;
            lastGalleryTriggerPressed_=true; // Require release after clicking DISPOSE.
            if(immersiveSceneActive_)leaveImmersiveScene();
            setEditingMode(false);
            imguiCarousel_.sceneStatus="GALLERY: move right controller, trigger to place";
        }
        if(imguiCarousel_.scenePortalCancel) {
            imguiCarousel_.scenePortalCancel=false;
            pendingGalleryFloorAction_=0;
            imguiCarousel_.sceneStatus="Floor action cancelled";
        }
        if(imguiCarousel_.scenePortalSelect) {
            imguiCarousel_.scenePortalSelect=false;
            pendingGalleryFloorAction_=2;
            imguiCarousel_.sceneStatus="Aim at a floor portal and press trigger";
        }
        if(imguiCarousel_.scenePortalMove) {
            imguiCarousel_.scenePortalMove=false;
            pendingGalleryFloorAction_=3;
            imguiCarousel_.sceneStatus="Aim at new tracked floor position and press trigger";
        }
        if(imguiCarousel_.scenePortalDelete) {
            imguiCarousel_.scenePortalDelete=false;
            imguiCarousel_.sceneStatus=deleteSelectedGalleryPortal()?
                "Portal removed (saved scene kept)":"Portal removal failed";
        }
        if(imguiCarousel_.sceneLoadEdit) {
            imguiCarousel_.sceneLoadEdit=false;
            const int index=imguiCarousel_.selectedScene;
            const bool valid=index>=0 && static_cast<size_t>(index)<sceneIds_.size();
            // CHARGER is an editor action only. In particular, do not
            // treat the built-in mechanical cannon as a walk-in portal.
            const bool ok=imguiCarousel_.editMode && !immersiveSceneActive_ &&
                          valid && loadSavedScene(sceneIds_[index]);
            if(ok)editingSavedSceneId_=sceneIds_[index];
            imguiCarousel_.sceneStatus=ok?"Scene loaded in editor":"Cannot load selected scene in editor";
        }
        if(imguiCarousel_.sceneLoad) {
            imguiCarousel_.sceneLoad=false;
            if(imguiCarousel_.selectedScene>=0 &&
               static_cast<std::size_t>(imguiCarousel_.selectedScene)<sceneIds_.size())
                imguiCarousel_.sceneStatus=
                    (sceneIds_[imguiCarousel_.selectedScene]==mechanicalCannonSceneId_
                        ? enterImmersiveScene(sceneIds_[imguiCarousel_.selectedScene])
                        : loadSavedScene(sceneIds_[imguiCarousel_.selectedScene])) ?
                    "Scene loaded":"Load failed";
        }
        if(imguiCarousel_.voxenClear){
            editingSavedSceneId_.reset();
            voxens_.clear();
            placementHistory_.clear();
            smokePaintDirty_=true;
            lastVoxenValid_=false;
            imguiCarousel_.voxenClear=false;
        }
#ifdef VOXEN_WITH_GLB_IMPORT
        if(imguiCarousel_.glbRescan) {
            imguiCarousel_.glbRescan=false;
            rescanGlbAssets();
            imguiCarousel_.glbSelected=0;
            glbLoadedSelection_=-1;
            imguiCarousel_.glbStatus="Asset list refreshed";
        }
        if(imguiCarousel_.glbPlaceScene || imguiCarousel_.glbPlaceGallery) {
            const bool gallery=imguiCarousel_.glbPlaceGallery;
            imguiCarousel_.glbPlaceScene=false;
            imguiCarousel_.glbPlaceGallery=false;
            const auto i=imguiCarousel_.glbSelected;
            if(i<0 || static_cast<size_t>(i)>=glbAssetPaths_.size()) {
                imguiCarousel_.glbStatus="Select a GLB first";
            } else if(gallery && (!portalManager_ || !portalManager_->localized())) {
                imguiCarousel_.glbStatus="Gallery placement needs a localized Meta room";
            } else {
                const auto hit=gallery?galleryFloorHit():std::optional<voxen::gallery::FloorHit>{};
                if(gallery && !hit) {
                    imguiCarousel_.glbStatus="Aim controller at a tracked floor first";
                } else if(!gallery && !controllerTracked_[1]) {
                    imguiCarousel_.glbStatus="Right controller is not tracked";
                } else {
                    const auto& pos=controllerPoses_[1].position;
                    // Scene: initial position at right controller; gallery: floor hit.
                    if(!gallery) glbPlacement_={pos.x,pos.y,pos.z-0.3f};
                    else glbPlacement_=hit->localPose.positionMeters;
                    if(loadDemoGlb(glbAssetPaths_[i])) {
                        glbInGallery_=gallery;
                        glbPlaced_=true;
                        glbPreview_=false;
                        glbLoadedSelection_=i;
                        imguiCarousel_.glbStatus=gallery?"GLB placed on tracked gallery floor":"GLB placed in scene";
                    } else imguiCarousel_.glbStatus="GLB decode / Vulkan upload failed";
                }
            }
        }
#endif
#ifdef __ANDROID__
        if(imguiCarousel_.videoRescanRequest) {
            imguiCarousel_.videoRescanRequest=false;
            const auto selected=imguiCarousel_.videoSelected;
            const std::string previous=selected>=0 &&
                static_cast<std::size_t>(selected)<imguiCarousel_.videoFiles.size()
                    ? imguiCarousel_.videoFiles[selected] : std::string{};
            imguiCarousel_.videoFiles=scanVideoFiles();
            const auto found=std::find(imguiCarousel_.videoFiles.begin(),
                imguiCarousel_.videoFiles.end(),previous);
            imguiCarousel_.videoSelected=found==imguiCarousel_.videoFiles.end()
                ? -1 : static_cast<int>(found-imguiCarousel_.videoFiles.begin());
        }
#endif
        if(imguiCarousel_.musicRescan){
            imguiCarousel_.musicRescan=false;
            mp3Library_.shutdown();
            mp3Library_.refresh();
            imguiCarousel_.musicFile=0;
        }
        const bool procedural=imguiCarousel_.musicSource==0;
        const bool sceneAudio=(editingMode() || immersiveSceneActive_) && imguiCarousel_.musicPlaying;
        ambientMusic_.configure(imguiCarousel_.musicTrack,
            procedural&&sceneAudio,imguiCarousel_.musicVolume);
        int activeMp3=procedural?-1:imguiCarousel_.musicFile;
        bool playMp3=!procedural&&sceneAudio;
        float mp3Gain=imguiCarousel_.musicVolume;
        // Gallery preview: reuse the MP3 decoder for the nearest audible portal.
        // Only one MediaPlayer is available; multiple sources cannot overlap.
        if(!editingMode() && !immersiveSceneActive_ && portalManager_ &&
           portalManager_->localized() && pendingGalleryFloorAction_==0) {
            float loudest=0.f;
            float bestPan=0.f;
            const auto& tracks=mp3Library_.titles();
            for(const auto& portal:portalManager_->visible()) {
                if(portal.audio.filename.empty())continue;
                const auto& p=portal.localPose.positionMeters;
                const float dx=galleryHeadPosition_.x-p[0];
                const float dy=galleryHeadPosition_.y-p[1];
                const float dz=galleryHeadPosition_.z-p[2];
                const float distance=std::sqrt(dx*dx+dy*dy+dz*dz);
                const float gain=voxen::gallery::portalProximityGain(portal.audio,distance);
                if(gain<=loudest)continue;
                const auto it=std::find(tracks.begin(),tracks.end(),portal.audio.filename);
                if(it==tracks.end())continue;
                loudest=gain;
                const float horizontal=std::sqrt(dx*dx+dz*dz);
                bestPan=horizontal>0.001f?std::clamp(
                    -(dx*galleryHeadRight_.x+dz*galleryHeadRight_.z)/horizontal,
                    -1.f,1.f):0.f;
                activeMp3=static_cast<int>(std::distance(tracks.begin(),it));
            }
            const auto now=std::chrono::steady_clock::now();
            const float dt=galleryAudioUpdatedAt_.time_since_epoch().count()==0
                ? 0.016f : std::clamp(std::chrono::duration<float>(
                    now-galleryAudioUpdatedAt_).count(),0.f,0.1f);
            galleryAudioUpdatedAt_=now;
            // Fade out before changing MediaPlayer source; otherwise switching
            // cylinders restarts the next MP3 at full gain.
            if(activeMp3!=galleryAudioTrack_ && galleryAudioSmoothedGain_>0.015f) {
                loudest=0.f;
                activeMp3=galleryAudioTrack_;
            } else if(activeMp3!=galleryAudioTrack_) {
                galleryAudioTrack_=activeMp3;
                galleryAudioSmoothedGain_=0.f;
            }
            const float tau=loudest>galleryAudioSmoothedGain_?0.35f:0.22f;
            const float alpha=1.f-std::exp(-dt/tau);
            galleryAudioSmoothedGain_+=alpha*(loudest-galleryAudioSmoothedGain_);
            mp3Gain=galleryAudioSmoothedGain_;
            galleryAudioPan_=bestPan;
            playMp3=galleryAudioTrack_>=0 && mp3Gain>0.001f;
            activeMp3=galleryAudioTrack_;
        }
        else {
            galleryAudioTrack_=-1;
            galleryAudioSmoothedGain_=0.f;
            galleryAudioUpdatedAt_={};
        }
        if(!editingMode() && !immersiveSceneActive_) {
            // Equal-power pan. Android MediaPlayer supports independent L/R gains,
            // but this is stereo panning, not HRTF or acoustic occlusion.
            const float pan=std::clamp(galleryAudioPan_,-1.f,1.f);
            const float angle=(pan+1.f)*0.78539816339f;
            mp3Library_.updateStereo(activeMp3,playMp3,
                mp3Gain*std::cos(angle)*1.41421356f,
                mp3Gain*std::sin(angle)*1.41421356f);
        } else mp3Library_.update(activeMp3,playMp3,mp3Gain);
        // Visible cursor proves that ray → panel UV mapping reaches ImGui.
        if(aiming) {
            ImGui::GetForegroundDrawList()->AddCircleFilled(
                ImVec2(cursorX,cursorY),7.f,IM_COL32(100,255,150,255));
        }
        ImGui::Render();
        nativeMenuPage_=imguiCarousel_.page;
        // ImDrawData is now available for a future offscreen VkImage renderer.
        // For now the old phosphor GLSL panel is still rendered below.
    }
#endif
    if (!firstFrameLogged_) {
#ifdef __ANDROID__
        __android_log_print(ANDROID_LOG_INFO, "Voxen", "Rendering first stereo projection frame");
#else
        std::printf("[Voxen] Rendering first stereo projection frame\n");
#endif
    }
    const float uiMs=perfMs(frameStart);
    const auto physicsStart=PerfClock::now();
    // Advance physics once per stereo frame, never separately for each eye.
#ifdef VOXEN_WITH_IMGUI
    const auto physicsNow=std::chrono::steady_clock::now();
    const float physicsDt=lastPhysicsFrame_.time_since_epoch().count()==0 ? 0.f :
        std::clamp(std::chrono::duration<float>(physicsNow-lastPhysicsFrame_).count(),0.f,0.1f);
    lastPhysicsFrame_=physicsNow;
    advanceHandProjectiles(physicsDt);
    if(std::any_of(voxens_.begin(),voxens_.end(),
        [](const auto& v){return v.preset<20 && v.motionEnabled;})){
        physicsAccumulator_=std::min(physicsAccumulator_+physicsDt,2.f/60.f);
        constexpr float step=1.f/60.f;
        for(int steps=0;physicsAccumulator_>=step && steps<2;++steps){
            advanceVoxenPhysics(step,imguiCarousel_.motionGravity,
                imguiCarousel_.motionBounce,
                imguiCarousel_.motionMode,imguiCarousel_.swarmRadius,
                imguiCarousel_.swarmStrength,imguiCarousel_.swarmSeparation,
                imguiCarousel_.collideRoomMesh);
            physicsAccumulator_-=step;
        }
    }else physicsAccumulator_=0.f;
#endif
    const float physicsMs=perfMs(physicsStart);
    const auto sceneStart=PerfClock::now();
    // Select one LOD per object before rendering either eye. Hysteresis
    // prevents thrashing at thresholds and guarantees identical stereo meshes.
    const XrVector3f center{
        0.5f*(views[0].pose.position.x+views[1].pose.position.x),
        0.5f*(views[0].pose.position.y+views[1].pose.position.y),
        0.5f*(views[0].pose.position.z+views[1].pose.position.z)
    };
    viewerPosition_={center.x,center.y,center.z};
    // Rotate local +X into world space for head-relative stereo panning.
    const auto& hq=views[0].pose.orientation;
    galleryHeadRight_={1.f-2.f*(hq.y*hq.y+hq.z*hq.z),
        2.f*(hq.x*hq.y+hq.z*hq.w),
        2.f*(hq.x*hq.z-hq.y*hq.w)};
    // Compute the spatial white wipe once per stereo frame. 550 ms of final
    // explosion, followed by a 600 ms white sweep; reverse it over Gallery.
    transitionWhiteCoverage_=0.f;
    const auto transitionNow=std::chrono::steady_clock::now();
    if(immersiveSceneActive_ && victoryExitAt_.time_since_epoch().count()!=0) {
        const float remaining=std::chrono::duration<float>(
            victoryExitAt_-transitionNow).count();
        transitionWhiteCoverage_=std::clamp(1.f-remaining/0.60f,0.f,1.f);
    } else if(galleryRevealStarted_.time_since_epoch().count()!=0) {
        const float elapsed=std::chrono::duration<float>(
            transitionNow-galleryRevealStarted_).count();
        if(elapsed>=0.65f)galleryRevealStarted_={};
        else transitionWhiteCoverage_=1.f-std::clamp(elapsed/0.65f,0.f,1.f);
    }
    // Final impact blooms for 0.5s; the short hold is the victory transition.
    // Reuse the normal leave path to unload scene audio/objects and restore Sobel.
    if(immersiveSceneActive_ && victoryExitAt_.time_since_epoch().count()!=0 &&
       std::chrono::steady_clock::now()>=victoryExitAt_)leaveImmersiveScene();
    updateGalleryWalkIn(center);
    for(auto& v:voxens_){
        if(v.preset!=2)continue;
        const float dx=v.position[0]-center.x;
        const float dy=v.position[1]-center.y;
        const float dz=v.position[2]-center.z;
        const float distance=std::sqrt(dx*dx+dy*dy+dz*dz);
        const float apparent=v.scale/std::max(distance,0.15f);
        // Base switches at 0.24 / 0.11, with a 15% hysteresis band.
        if(v.lodLevel<0) v.lodLevel=apparent>=0.24f?0:(apparent>=0.11f?1:2);
        else if(v.lodLevel==0 && apparent<0.204f)v.lodLevel=1;
        else if(v.lodLevel==1){
            if(apparent>0.276f)v.lodLevel=0;
            else if(apparent<0.0935f)v.lodLevel=2;
        }else if(v.lodLevel==2 && apparent>0.1265f)v.lodLevel=1;
    }
    const float sceneMs=perfMs(sceneStart);
    for (uint32_t eye = 0; eye < eyes_.size(); ++eye) {
        const auto swapStart=PerfClock::now();
        auto& swapchain = eyes_[eye];

        XrSwapchainImageAcquireInfo acquireInfo{XR_TYPE_SWAPCHAIN_IMAGE_ACQUIRE_INFO};
        uint32_t imageIndex = 0;
        checkXr(xrAcquireSwapchainImage(swapchain.handle, &acquireInfo, &imageIndex), "xrAcquireSwapchainImage");

        XrSwapchainImageWaitInfo waitInfo{XR_TYPE_SWAPCHAIN_IMAGE_WAIT_INFO};
        waitInfo.timeout = XR_INFINITE_DURATION;
        checkXr(xrWaitSwapchainImage(swapchain.handle, &waitInfo), "xrWaitSwapchainImage");

        framePerf.xrSwap+=perfMs(swapStart);
        renderImage(swapchain, imageIndex, views[eye]);
        const auto releaseStart=PerfClock::now();

        XrSwapchainImageReleaseInfo releaseInfo{XR_TYPE_SWAPCHAIN_IMAGE_RELEASE_INFO};
        checkXr(xrReleaseSwapchainImage(swapchain.handle, &releaseInfo), "xrReleaseSwapchainImage");
        framePerf.xrSwap+=perfMs(releaseStart);

        auto& projection = projectionViews[eye];
        projection = {XR_TYPE_COMPOSITION_LAYER_PROJECTION_VIEW};
        projection.pose = views[eye].pose;
        projection.fov = views[eye].fov;
        projection.subImage.swapchain = swapchain.handle;
        projection.subImage.imageRect.offset = {0, 0};
        projection.subImage.imageRect.extent = {swapchain.width, swapchain.height};
        projection.subImage.imageArrayIndex = 0;
    }

    const float totalMs=perfMs(frameStart);
    static auto lastSlowLog=PerfClock::time_point{};
    if(totalMs>20.f && PerfClock::now()-lastSlowLog>=std::chrono::milliseconds(250)) {
        lastSlowLog=PerfClock::now();
        const char* fmt="SLOW frame_total_ms=%.2f ui_ms=%.2f physics_ms=%.2f scene_ms=%.2f brush_build_ms=%.2f brush_upload_ms=%.2f record_ms=%.2f fence_wait_ms=%.2f xr_swap_ms=%.2f objects=%zu";
#ifdef __ANDROID__
        __android_log_print(ANDROID_LOG_INFO,"VoxenPerf",fmt,totalMs,uiMs,physicsMs,sceneMs,framePerf.brushBuild,framePerf.brushUpload,framePerf.record,framePerf.fence,framePerf.xrSwap,voxens_.size());
#else
        std::printf(fmt,totalMs,uiMs,physicsMs,sceneMs,framePerf.brushBuild,framePerf.brushUpload,framePerf.record,framePerf.fence,framePerf.xrSwap,voxens_.size());
        std::printf("\n");
#endif
    }
    // Throttled diagnostic while the native Vulkan HUD is under construction.
    // GPU timestamp is measured per eye; this value is the last eye rendered.
    static auto lastStatsLog = std::chrono::steady_clock::now();
    const auto now = std::chrono::steady_clock::now();
    if (now - lastStatsLog >= std::chrono::seconds(2)) {
        lastStatsLog = now;
        uint32_t lodCounts[3]={};
        uint64_t displayedTriangles=0;
        for(const auto& object:voxens_){
            if(object.preset!=2)continue;
            const int lod=std::clamp(object.lodLevel,0,2);
            if(mandelbulbLods_[lod].indexCount==0)continue;
            ++lodCounts[lod];
            displayedTriangles+=mandelbulbLods_[lod].indexCount/3;
        }
#ifdef __ANDROID__
        if (gpuTimestampPool_ != VK_NULL_HANDLE && completedGpuSamples_ > 0)
            __android_log_print(ANDROID_LOG_INFO,"VoxenPerf","GPU last-eye %.2f ms",lastGpuMs_);
        else
            __android_log_print(ANDROID_LOG_INFO,"VoxenPerf","GPU N/A (timestamps unsupported)");
        __android_log_print(ANDROID_LOG_INFO,"VoxenPerf",
            "Mandelbulb LOD instances: L0=%u L1=%u L2=%u triangles/eye=%llu",
            lodCounts[0],lodCounts[1],lodCounts[2],
            static_cast<unsigned long long>(displayedTriangles));
#else
        if (gpuTimestampPool_ != VK_NULL_HANDLE && completedGpuSamples_ > 0)
            std::printf("[VoxenPerf] GPU last-eye %.2f ms\\n",lastGpuMs_);
        else
            std::printf("[VoxenPerf] GPU N/A (timestamps unsupported)\\n");
        std::printf("[VoxenPerf] Mandelbulb LOD instances: L0=%u L1=%u L2=%u triangles/eye=%llu\\n",
            lodCounts[0],lodCounts[1],lodCounts[2],
            static_cast<unsigned long long>(displayedTriangles));
#endif
    }
    if (!firstFrameLogged_) {
#ifdef __ANDROID__
        __android_log_print(ANDROID_LOG_INFO, "Voxen", "First stereo projection frame rendered");
#else
        std::printf("[Voxen] First stereo projection frame rendered\n");
#endif
        firstFrameLogged_ = true;
    }
}

bool XrSwapchainRenderer::activateTiltScene(const std::filesystem::path& source) {
    try {
#ifdef __ANDROID__
        const std::filesystem::path root="/sdcard/Android/data/org.voxen.xr/files";
#else
        const std::filesystem::path root=".";
#endif
        if(source.extension()==".vxmesh") {
            if(device_==VK_NULL_HANDLE)return false;
            auto scene=voxen::render::openbrush::readCompiledScene(source.string());
            auto packed=voxen::render::openbrush::packMeshes(scene);
#ifdef VOXEN_WITH_GLB_IMPORT
            const bool containsSmoke=std::any_of(scene.meshes.begin(),scene.meshes.end(),
                [](const auto& mesh) {
                    return mesh.brushGuid=="70d79cca-b159-4f35-990c-f02193947fe8";
                });
            if(containsSmoke) {
                const auto tex=root/"tilts"/
                    "Smoke-70d79cca-b159-4f35-990c-f02193947fe8-MainTex.png";
                loadOpenBrushSmokeTexture(tex);
            }
#endif
            vkDeviceWaitIdle(device_);
            openbrushDotsGpu_.destroy(device_);
            openbrushMeshGpu_.destroy(device_);
            openbrushMeshGpu_.upload(device_,physicalDevice_,packed);
            return !openbrushMeshGpu_.empty();
        }
        // Source files are immutable inputs. Cache is isolated per file and
        // invalidated when size or modification time changes.
        auto result=voxen::render::openbrush::loadTiltDotsCached(source,root/"tilt-cache");
        if(result.dots.empty()) {
#ifdef __ANDROID__
            __android_log_print(ANDROID_LOG_WARN,"VoxenOpenBrush",
                "Tilt has no supported Dots: %s",source.string().c_str());
#endif
            return false;
        }
        if(device_==VK_NULL_HANDLE)return false;
        // Caller must invoke this at a scene transition, not mid-frame.
        vkDeviceWaitIdle(device_);
        openbrushDotsGpu_.destroy(device_);
        openbrushMeshGpu_.destroy(device_);
        openbrushDotsGpu_.upload(device_,physicalDevice_,result.dots);
#ifdef __ANDROID__
        __android_log_print(ANDROID_LOG_INFO,"VoxenOpenBrush",
            "Activated %s: %u Dots (%s)",source.filename().string().c_str(),
            openbrushDotsGpu_.count(),result.cacheHit?"cache":"decoded");
#endif
        return true;
    } catch(const std::exception& e) {
#ifdef __ANDROID__
        __android_log_print(ANDROID_LOG_ERROR,"VoxenOpenBrush",
            "Tilt activation failed: %s",e.what());
#else
        std::fprintf(stderr,"Tilt activation failed: %s\\n",e.what());
#endif
        return false;
    }
}
void XrSwapchainRenderer::deactivateTiltScene() {
    if(device_!=VK_NULL_HANDLE) {
        vkDeviceWaitIdle(device_);
        openbrushDotsGpu_.destroy(device_);
        openbrushMeshGpu_.destroy(device_);
    }
}

void XrSwapchainRenderer::shutdown() noexcept {
#ifdef VOXEN_WITH_GLB_IMPORT
    // Join the worker before destroying renderer state and scene storage.
    if(panoramaDecodeFuture_.valid()) {
        panoramaDecodeFuture_.wait();
        try { (void)panoramaDecodeFuture_.get(); } catch(...) {}
    }
#endif
    mp3Library_.shutdown();
    ambientMusic_.stop();
    if (device_ != VK_NULL_HANDLE) vkDeviceWaitIdle(device_);
#ifdef VOXEN_WITH_IMGUI
    imguiSurface_.shutdown();
    if (imguiContextOwned_ && ImGui::GetCurrentContext() != nullptr) {
        ImGui::DestroyContext();
        imguiContextOwned_=false;
    }
#endif
    if (device_ != VK_NULL_HANDLE) {
        vkDeviceWaitIdle(device_);
    }

    for (auto& eye : eyes_) {
        for (auto fb : eye.framebuffers) if (fb != VK_NULL_HANDLE) vkDestroyFramebuffer(device_, fb, nullptr);
        for (auto view : eye.views) if (view != VK_NULL_HANDLE) vkDestroyImageView(device_, view, nullptr);
        eye.framebuffers.clear(); eye.views.clear();
        if (eye.depthView != VK_NULL_HANDLE) { vkDestroyImageView(device_, eye.depthView, nullptr); eye.depthView = VK_NULL_HANDLE; }
        if (eye.depthImage != VK_NULL_HANDLE) { vkDestroyImage(device_, eye.depthImage, nullptr); eye.depthImage = VK_NULL_HANDLE; }
        if (eye.depthMemory != VK_NULL_HANDLE) { vkFreeMemory(device_, eye.depthMemory, nullptr); eye.depthMemory = VK_NULL_HANDLE; }
        if (eye.handle != XR_NULL_HANDLE) {
            xrDestroySwapchain(eye.handle);
            eye.handle = XR_NULL_HANDLE;
        }
        eye.images.clear();
        eye.layouts.clear();
    }

#ifdef VOXEN_WITH_GLB_IMPORT
    if(galleryPictureDecodeFuture_.valid()) {
        galleryPictureDecodeFuture_.wait();
        try { (void)galleryPictureDecodeFuture_.get(); } catch(...) {}
    }
    releaseGalleryPictureGpu();
    releasePanoramaGpu();
#endif
    if(panoramaPipeline_) { vkDestroyPipeline(device_,panoramaPipeline_,nullptr); panoramaPipeline_=VK_NULL_HANDLE; }
    if(panoramaPipelineLayout_) { vkDestroyPipelineLayout(device_,panoramaPipelineLayout_,nullptr); panoramaPipelineLayout_=VK_NULL_HANDLE; }
    if(panoramaSetLayout_) { vkDestroyDescriptorSetLayout(device_,panoramaSetLayout_,nullptr); panoramaSetLayout_=VK_NULL_HANDLE; }
    if(organicSpherePipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,organicSpherePipeline_,nullptr);organicSpherePipeline_=VK_NULL_HANDLE;}
    if(torusKnotPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,torusKnotPipeline_,nullptr);torusKnotPipeline_=VK_NULL_HANDLE;}
    if(spikeBloomPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,spikeBloomPipeline_,nullptr);spikeBloomPipeline_=VK_NULL_HANDLE;}
    if(jellyfishPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,jellyfishPipeline_,nullptr);jellyfishPipeline_=VK_NULL_HANDLE;}
    if(tentacleCreaturePipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,tentacleCreaturePipeline_,nullptr);tentacleCreaturePipeline_=VK_NULL_HANDLE;}
    if(earthwormPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,earthwormPipeline_,nullptr);earthwormPipeline_=VK_NULL_HANDLE;}
    if(cloudPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,cloudPipeline_,nullptr);cloudPipeline_=VK_NULL_HANDLE;}
    if(metaballsPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,metaballsPipeline_,nullptr);metaballsPipeline_=VK_NULL_HANDLE;}
    if(voxenPlasmaPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,voxenPlasmaPipeline_,nullptr);voxenPlasmaPipeline_=VK_NULL_HANDLE;}
    if(voxenSpheresPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,voxenSpheresPipeline_,nullptr);voxenSpheresPipeline_=VK_NULL_HANDLE;}
    if(voxenMandelbulbPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,voxenMandelbulbPipeline_,nullptr);voxenMandelbulbPipeline_=VK_NULL_HANDLE;}
    if(device_!=VK_NULL_HANDLE){openbrushDotsGpu_.destroy(device_);openbrushMeshGpu_.destroy(device_);nativeParticleGpu_.destroy(device_);
    }
    if(openbrushBubblesPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,openbrushBubblesPipeline_,nullptr);openbrushBubblesPipeline_=VK_NULL_HANDLE;}
    if(openbrushLightningPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,openbrushLightningPipeline_,nullptr);openbrushLightningPipeline_=VK_NULL_HANDLE;}
    if(openbrushNeonTrailsPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,openbrushNeonTrailsPipeline_,nullptr);openbrushNeonTrailsPipeline_=VK_NULL_HANDLE;}
    if(openbrushMagicDustPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,openbrushMagicDustPipeline_,nullptr);openbrushMagicDustPipeline_=VK_NULL_HANDLE;}
    if(openbrushChromaticWavePipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,openbrushChromaticWavePipeline_,nullptr);openbrushChromaticWavePipeline_=VK_NULL_HANDLE;}
    if(openbrushElectricityPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,openbrushElectricityPipeline_,nullptr);openbrushElectricityPipeline_=VK_NULL_HANDLE;}
    if(openbrushEmbersPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,openbrushEmbersPipeline_,nullptr);openbrushEmbersPipeline_=VK_NULL_HANDLE;}
    if(openbrushSnowPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,openbrushSnowPipeline_,nullptr);openbrushSnowPipeline_=VK_NULL_HANDLE;}
    if(openbrushFirePipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,openbrushFirePipeline_,nullptr);openbrushFirePipeline_=VK_NULL_HANDLE;}
    if(openbrushSunPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,openbrushSunPipeline_,nullptr);openbrushSunPipeline_=VK_NULL_HANDLE;}
    if(openbrushChaosCityPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,openbrushChaosCityPipeline_,nullptr);openbrushChaosCityPipeline_=VK_NULL_HANDLE;}
    if(openbrushSmokePipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,openbrushSmokePipeline_,nullptr);openbrushSmokePipeline_=VK_NULL_HANDLE;}
    if(openbrushSmokePipelineLayout_!=VK_NULL_HANDLE){vkDestroyPipelineLayout(device_,openbrushSmokePipelineLayout_,nullptr);openbrushSmokePipelineLayout_=VK_NULL_HANDLE;}
    if(openbrushMeshPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,openbrushMeshPipeline_,nullptr);openbrushMeshPipeline_=VK_NULL_HANDLE;}
    if(openbrushMeshPipelineLayout_!=VK_NULL_HANDLE){vkDestroyPipelineLayout(device_,openbrushMeshPipelineLayout_,nullptr);openbrushMeshPipelineLayout_=VK_NULL_HANDLE;}
    if(openbrushDotsPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,openbrushDotsPipeline_,nullptr);openbrushDotsPipeline_=VK_NULL_HANDLE;}
    if(openbrushDotsPipelineLayout_!=VK_NULL_HANDLE){vkDestroyPipelineLayout(device_,openbrushDotsPipelineLayout_,nullptr);openbrushDotsPipelineLayout_=VK_NULL_HANDLE;}
    if(voxenMandelbulbLitPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,voxenMandelbulbLitPipeline_,nullptr);voxenMandelbulbLitPipeline_=VK_NULL_HANDLE;}
#ifdef VOXEN_WITH_GLB_IMPORT
    releaseOpenBrushSmokeTexture();
    releaseGlbGpu();
    if(glbPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,glbPipeline_,nullptr);glbPipeline_=VK_NULL_HANDLE;}
    if(glbOriginalPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,glbOriginalPipeline_,nullptr);glbOriginalPipeline_=VK_NULL_HANDLE;}
    if(glbTexturedPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,glbTexturedPipeline_,nullptr);glbTexturedPipeline_=VK_NULL_HANDLE;}
    if(glbTexturePipelineLayout_!=VK_NULL_HANDLE){vkDestroyPipelineLayout(device_,glbTexturePipelineLayout_,nullptr);glbTexturePipelineLayout_=VK_NULL_HANDLE;}
    if(glbTextureSetLayout_!=VK_NULL_HANDLE){vkDestroyDescriptorSetLayout(device_,glbTextureSetLayout_,nullptr);glbTextureSetLayout_=VK_NULL_HANDLE;}
#endif
    for(auto& lod:mandelbulbLods_){
        if(lod.vertexBuffer!=VK_NULL_HANDLE)vkDestroyBuffer(device_,lod.vertexBuffer,nullptr);
        if(lod.indexBuffer!=VK_NULL_HANDLE)vkDestroyBuffer(device_,lod.indexBuffer,nullptr);
        if(lod.vertexMemory!=VK_NULL_HANDLE)vkFreeMemory(device_,lod.vertexMemory,nullptr);
        if(lod.indexMemory!=VK_NULL_HANDLE)vkFreeMemory(device_,lod.indexMemory,nullptr);
        lod={};
    }
    if(voxenAttractorPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,voxenAttractorPipeline_,nullptr);voxenAttractorPipeline_=VK_NULL_HANDLE;}
    if(voxenFractalPyramidPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,voxenFractalPyramidPipeline_,nullptr);voxenFractalPyramidPipeline_=VK_NULL_HANDLE;}
    if(voxenPhyllotaxisPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,voxenPhyllotaxisPipeline_,nullptr);voxenPhyllotaxisPipeline_=VK_NULL_HANDLE;}
    if(voxenStickmanEchoPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,voxenStickmanEchoPipeline_,nullptr);voxenStickmanEchoPipeline_=VK_NULL_HANDLE;}
    if(voxenCacodemonPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,voxenCacodemonPipeline_,nullptr);voxenCacodemonPipeline_=VK_NULL_HANDLE;}
    if(voxenGoldeenPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,voxenGoldeenPipeline_,nullptr);voxenGoldeenPipeline_=VK_NULL_HANDLE;}
    if(voxenPbrSmilePipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,voxenPbrSmilePipeline_,nullptr);voxenPbrSmilePipeline_=VK_NULL_HANDLE;}
    if(voxenCubeCloudPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,voxenCubeCloudPipeline_,nullptr);voxenCubeCloudPipeline_=VK_NULL_HANDLE;}
    if(voxenRubikCubePipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,voxenRubikCubePipeline_,nullptr);voxenRubikCubePipeline_=VK_NULL_HANDLE;}
    voxens_.clear();
            smokePaintDirty_=true;
    if (laserPipeline_ != VK_NULL_HANDLE) { vkDestroyPipeline(device_, laserPipeline_, nullptr); laserPipeline_ = VK_NULL_HANDLE; }
    if (liquidRoomPipeline_ != VK_NULL_HANDLE) { vkDestroyPipeline(device_,liquidRoomPipeline_,nullptr); liquidRoomPipeline_=VK_NULL_HANDLE; }
    if (solidWallPipeline_ != VK_NULL_HANDLE) { vkDestroyPipeline(device_,solidWallPipeline_,nullptr); solidWallPipeline_=VK_NULL_HANDLE; }
    if (meshWirePipeline_ != VK_NULL_HANDLE) { vkDestroyPipeline(device_,meshWirePipeline_,nullptr); meshWirePipeline_=VK_NULL_HANDLE; }
    if (handOutlinePipeline_ != VK_NULL_HANDLE) { vkDestroyPipeline(device_,handOutlinePipeline_,nullptr); handOutlinePipeline_=VK_NULL_HANDLE; }
    if(meshDepthPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,meshDepthPipeline_,nullptr);meshDepthPipeline_=VK_NULL_HANDLE;}
    if(matrixRainPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,matrixRainPipeline_,nullptr);matrixRainPipeline_=VK_NULL_HANDLE;}
    if(chromaticEdgesPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,chromaticEdgesPipeline_,nullptr);chromaticEdgesPipeline_=VK_NULL_HANDLE;}
    if(cosmicPalettePipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,cosmicPalettePipeline_,nullptr);cosmicPalettePipeline_=VK_NULL_HANDLE;}
    if(synthwaveSunsetPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,synthwaveSunsetPipeline_,nullptr);synthwaveSunsetPipeline_=VK_NULL_HANDLE;}
    if(oceanWavesPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,oceanWavesPipeline_,nullptr);oceanWavesPipeline_=VK_NULL_HANDLE;}
    if(universeWithinPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,universeWithinPipeline_,nullptr);universeWithinPipeline_=VK_NULL_HANDLE;}
    if(cyberCityPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,cyberCityPipeline_,nullptr);cyberCityPipeline_=VK_NULL_HANDLE;}
    if(voronoiFallPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,voronoiFallPipeline_,nullptr);voronoiFallPipeline_=VK_NULL_HANDLE;}
    if(tanGlitchPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,tanGlitchPipeline_,nullptr);tanGlitchPipeline_=VK_NULL_HANDLE;}
    if(heppGlowPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,heppGlowPipeline_,nullptr);heppGlowPipeline_=VK_NULL_HANDLE;}
    if(phiFieldPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,phiFieldPipeline_,nullptr);phiFieldPipeline_=VK_NULL_HANDLE;}
    if(soundDemoPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,soundDemoPipeline_,nullptr);soundDemoPipeline_=VK_NULL_HANDLE;}
    if(midnightRidePipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,midnightRidePipeline_,nullptr);midnightRidePipeline_=VK_NULL_HANDLE;}
    if(rainbowSpiralPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,rainbowSpiralPipeline_,nullptr);rainbowSpiralPipeline_=VK_NULL_HANDLE;}
    if(mobiusSpiralPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,mobiusSpiralPipeline_,nullptr);mobiusSpiralPipeline_=VK_NULL_HANDLE;}
    if(thereminWavePipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,thereminWavePipeline_,nullptr);thereminWavePipeline_=VK_NULL_HANDLE;}
    if(geometricKaleidoscopePipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,geometricKaleidoscopePipeline_,nullptr);geometricKaleidoscopePipeline_=VK_NULL_HANDLE;}
    if(mandelbrotZoomPipeline_!=VK_NULL_HANDLE){vkDestroyPipeline(device_,mandelbrotZoomPipeline_,nullptr);mandelbrotZoomPipeline_=VK_NULL_HANDLE;}
    if(meshDepthBuffer_!=VK_NULL_HANDLE){vkDestroyBuffer(device_,meshDepthBuffer_,nullptr);meshDepthBuffer_=VK_NULL_HANDLE;}
    if(meshDepthMemory_!=VK_NULL_HANDLE){vkFreeMemory(device_,meshDepthMemory_,nullptr);meshDepthMemory_=VK_NULL_HANDLE;}
    meshDepthVertexCount_=0;
    if(meshWireBuffer_!=VK_NULL_HANDLE){vkDestroyBuffer(device_,meshWireBuffer_,nullptr);meshWireBuffer_=VK_NULL_HANDLE;}
    if(meshWireMemory_!=VK_NULL_HANDLE){vkFreeMemory(device_,meshWireMemory_,nullptr);meshWireMemory_=VK_NULL_HANDLE;}
    meshWireVertexCount_=0;
    if (carouselPipeline_ != VK_NULL_HANDLE) { vkDestroyPipeline(device_,carouselPipeline_,nullptr); carouselPipeline_=VK_NULL_HANDLE; }
    if (galleryPortalPipeline_ != VK_NULL_HANDLE) { vkDestroyPipeline(device_,galleryPortalPipeline_,nullptr); galleryPortalPipeline_=VK_NULL_HANDLE; }
    if (galleryCylinderPicturePipeline_ != VK_NULL_HANDLE) { vkDestroyPipeline(device_,galleryCylinderPicturePipeline_,nullptr); galleryCylinderPicturePipeline_=VK_NULL_HANDLE; }
    if (surfacePicturePipeline_ != VK_NULL_HANDLE) { vkDestroyPipeline(device_,surfacePicturePipeline_,nullptr); surfacePicturePipeline_=VK_NULL_HANDLE; }
    if (surfacePreviewPipeline_ != VK_NULL_HANDLE) { vkDestroyPipeline(device_,surfacePreviewPipeline_,nullptr); surfacePreviewPipeline_=VK_NULL_HANDLE; }
    if (galleryPicturePipelineLayout_ != VK_NULL_HANDLE) { vkDestroyPipelineLayout(device_,galleryPicturePipelineLayout_,nullptr); galleryPicturePipelineLayout_=VK_NULL_HANDLE; }
    if (galleryCylinderPipeline_ != VK_NULL_HANDLE) { vkDestroyPipeline(device_,galleryCylinderPipeline_,nullptr); galleryCylinderPipeline_=VK_NULL_HANDLE; }
    if (galleryCylinderMatrixPipeline_ != VK_NULL_HANDLE) { vkDestroyPipeline(device_,galleryCylinderMatrixPipeline_,nullptr); galleryCylinderMatrixPipeline_=VK_NULL_HANDLE; }
    if (galleryCylinderOceanPipeline_ != VK_NULL_HANDLE) { vkDestroyPipeline(device_,galleryCylinderOceanPipeline_,nullptr); galleryCylinderOceanPipeline_=VK_NULL_HANDLE; }
    if (galleryCylinderLiquidPipeline_ != VK_NULL_HANDLE) { vkDestroyPipeline(device_,galleryCylinderLiquidPipeline_,nullptr); galleryCylinderLiquidPipeline_=VK_NULL_HANDLE; }
    if (mechanicalCannonPipeline_ != VK_NULL_HANDLE) { vkDestroyPipeline(device_,mechanicalCannonPipeline_,nullptr); mechanicalCannonPipeline_=VK_NULL_HANDLE; }
#ifdef VOXEN_WITH_IMGUI
    if (imguiPanelPipeline_ != VK_NULL_HANDLE) {vkDestroyPipeline(device_,imguiPanelPipeline_,nullptr);imguiPanelPipeline_=VK_NULL_HANDLE;}
    if (imguiPanelPipelineLayout_ != VK_NULL_HANDLE) {vkDestroyPipelineLayout(device_,imguiPanelPipelineLayout_,nullptr);imguiPanelPipelineLayout_=VK_NULL_HANDLE;}
#endif
    if (pipelineLayout_ != VK_NULL_HANDLE) { vkDestroyPipelineLayout(device_, pipelineLayout_, nullptr); pipelineLayout_ = VK_NULL_HANDLE; }
    if (renderPass_ != VK_NULL_HANDLE) { vkDestroyRenderPass(device_, renderPass_, nullptr); renderPass_ = VK_NULL_HANDLE; }

    if (gpuTimestampPool_ != VK_NULL_HANDLE) {
        vkDestroyQueryPool(device_, gpuTimestampPool_, nullptr);
        gpuTimestampPool_ = VK_NULL_HANDLE;
    }
    if (fence_ != VK_NULL_HANDLE) {
        vkDestroyFence(device_, fence_, nullptr);
        fence_ = VK_NULL_HANDLE;
    }
    if (commandPool_ != VK_NULL_HANDLE) {
        vkDestroyCommandPool(device_, commandPool_, nullptr);
        commandPool_ = VK_NULL_HANDLE;
    }

    commandBuffer_ = VK_NULL_HANDLE;
    queue_ = VK_NULL_HANDLE;
    device_ = VK_NULL_HANDLE;
    physicalDevice_ = VK_NULL_HANDLE;
    depthFormat_ = VK_FORMAT_UNDEFINED;
    session_ = XR_NULL_HANDLE;
}

} // namespace voxen::render
