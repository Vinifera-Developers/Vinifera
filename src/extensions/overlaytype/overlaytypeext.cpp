/*******************************************************************************
/*                 O P E N  S O U R C E  --  V I N I F E R A                  **
/*******************************************************************************
 *  @brief  Extended OverlayTypeClass class.
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 *  Copyright (c) 2020-2026 Vinifera contributors
 ******************************************************************************/

#include "always.h"

#include "overlaytypeext.h"

#include "ccini.h"
#include "extension.h"
#include "house.h"
#include "overlaytype.h"
#include "wwcrc.h"


/**
 *  Class constructor.
 *
 *  @author: CCHyper
 */
OverlayTypeClassExtension::OverlayTypeClassExtension(const OverlayTypeClass *this_ptr) :
    ObjectTypeClassExtension(this_ptr),
    IsWaterTunnel(false),
    AllowHumanBuildingPlacement(false)
{
    OverlayTypeExtensions.Add(this);
}


/**
 *  Class no-init constructor.
 *  
 *  @author: CCHyper
 */
OverlayTypeClassExtension::OverlayTypeClassExtension(const NoInitClass &noinit) :
    ObjectTypeClassExtension(noinit)
{
}


/**
 *  Class destructor.
 *  
 *  @author: CCHyper
 */
OverlayTypeClassExtension::~OverlayTypeClassExtension()
{
    OverlayTypeExtensions.Delete(this);
}


/**
 *  Retrieves the class identifier (CLSID) of the object.
 *  
 *  @author: CCHyper
 */
HRESULT OverlayTypeClassExtension::GetClassID(CLSID *lpClassID)
{
    if (lpClassID == nullptr) {
        return E_POINTER;
    }

    *lpClassID = __uuidof(this);

    return S_OK;
}


/**
 *  Initializes an object from the stream where it was saved previously.
 *  
 *  @author: CCHyper
 */
HRESULT OverlayTypeClassExtension::Load(IStream *pStm)
{
    HRESULT hr = ObjectTypeClassExtension::Load(pStm);
    if (FAILED(hr)) {
        return E_FAIL;
    }

    new (this) OverlayTypeClassExtension(NoInitClass());
    
    return hr;
}


/**
 *  Saves an object to the specified stream.
 *  
 *  @author: CCHyper
 */
HRESULT OverlayTypeClassExtension::Save(IStream *pStm, BOOL fClearDirty)
{
    HRESULT hr = ObjectTypeClassExtension::Save(pStm, fClearDirty);
    if (FAILED(hr)) {
        return hr;
    }

    return hr;
}


/**
 *  Return the raw size of class data for save/load purposes.
 *  
 *  @author: CCHyper
 */
int OverlayTypeClassExtension::Get_Object_Size() const
{
    return sizeof(*this);
}




/**
 *  Compute a unique crc value for this instance.
 *  
 *  @author: CCHyper
 */
void OverlayTypeClassExtension::Object_CRC(CRCEngine &crc) const
{
    crc(AllowHumanBuildingPlacement);
}


/**
 *  Fetches the extension data from the INI database.  
 *  
 *  @author: CCHyper
 */
bool OverlayTypeClassExtension::Read_INI(CCINIClass &ini)
{
    if (!ObjectTypeClassExtension::Read_INI(ini)) {
        return false;
    }

    const char *ini_name = Name();

    if (!ini.Is_Present(ini_name)) {
        return false;
    }

    IsWaterTunnel = ini.Get_Bool(ini_name, "WaterTunnel", IsWaterTunnel);
    AllowHumanBuildingPlacement = ini.Get_Bool(ini_name, "AllowHumanBuildingPlacement", AllowHumanBuildingPlacement);

    /**
     *  ObjectTypeClass::Read_INI attempts to preload the image from a MIX file.
     *  If you mark an object type DemandLoad=yes, and then place its image in a cached MIX,
     *  the game will incorrectly attempt to delete that image later. To avoid this,
     *  null the MIX-fetched image out now.
     */
    if (This()->IsDemandLoad) {
        This()->Image = nullptr;
    }

    IsInitialized = true;
    
    return true;
}


/**
 *  Checks whether a specific house can place buildings on top of this overlay.
 *
 *  @author: Rampastring
 */
bool OverlayTypeClassExtension::Allows_Building_Placement(const HouseClass* house) const
{
    if (This_Const()->IsWall) {
        return false;
    }

    // Ports over ts-patches logic of Insignificant=yes overlays allowing placement on top of them.
    if (This_Const()->IsInsignificant) {
        return true;
    }

    if (AllowHumanBuildingPlacement) {
        return house && house->Is_Human_Player();
    }

    return false;
}
