/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00470adc FUN_00470adc
 * Signature and identifiers may be inferred. Body: 00470adc-00470f7b
 * Decompiler message: 
 */

HRGN FUN_00470adc(int *param_1,uint param_2,uint param_3)

{
  DWORD *pDVar1;
  byte bVar2;
  HDC hdc;
  HBITMAP h;
  HGDIOBJ pvVar3;
  uint uVar4;
  HDC hdc_00;
  HGDIOBJ pvVar5;
  int iVar6;
  int iVar7;
  RGNDATA *lpData;
  undefined4 uVar8;
  HRGN pHVar9;
  undefined3 uVar10;
  uint *puVar11;
  HDC hdcSrc;
  int x1;
  int y1;
  DWORD rop;
  HRGN local_88;
  void *pvStack_74;
  uint uStack_70;
  HGLOBAL pvStack_6c;
  byte bStack_68;
  byte bStack_67;
  byte bStack_66;
  byte bStack_65;
  byte bStack_64;
  byte bStack_63;
  int iStack_60;
  int iStack_5c;
  int iStack_58;
  int iStack_54;
  BITMAPINFO local_50;
  undefined1 auStack_24 [8];
  int iStack_1c;
  uint uStack_18;
  int iStack_10;
  
  local_88 = (HRGN)0x0;
  if (param_1 != (int *)0x0) {
    hdc = CreateCompatibleDC((HDC)0x0);
    if (hdc != (HDC)0x0) {
      local_50.bmiHeader.biSize = 0x28;
      local_50.bmiHeader.biWidth = (**(code **)(*param_1 + 0x2c))();
      local_50.bmiHeader.biHeight = (**(code **)(*param_1 + 0x20))();
      local_50.bmiHeader.biPlanes = 1;
      local_50.bmiHeader.biBitCount = 0x20;
      local_50.bmiHeader.biCompression = 0;
      local_50.bmiHeader.biSizeImage = 0;
      local_50.bmiHeader.biXPelsPerMeter = 0;
      local_50.bmiHeader.biYPelsPerMeter = 0;
      local_50.bmiHeader.biClrUsed = 0;
      local_50.bmiHeader.biClrImportant = 0;
      h = CreateDIBSection(hdc,&local_50,0,&pvStack_74,(HANDLE)0x0,0);
      if (h != (HBITMAP)0x0) {
        pvVar3 = SelectObject(hdc,h);
        GetObjectA(h,0x18,auStack_24);
        while( true ) {
          uVar4 = uStack_18 & 0x80000003;
          if ((int)uVar4 < 0) {
            uVar4 = (uVar4 - 1 | 0xfffffffc) + 1;
          }
          if ((int)uVar4 < 1) break;
          uStack_18 = uStack_18 + 1;
        }
        hdc_00 = CreateCompatibleDC(hdc);
        pvVar5 = (HGDIOBJ)(**(code **)(*param_1 + 0x60))();
        pvVar5 = SelectObject(hdc_00,pvVar5);
        rop = 0xcc0020;
        y1 = 0;
        x1 = 0;
        hdcSrc = hdc_00;
        iVar6 = (**(code **)(*param_1 + 0x20))();
        iVar7 = (**(code **)(*param_1 + 0x2c))();
        BitBlt(hdc,0,0,iVar7,iVar6,hdcSrc,x1,y1,rop);
        uStack_70 = 100;
        pvStack_6c = GlobalAlloc(2,0x660);
        lpData = GlobalLock(pvStack_6c);
        (lpData->rdh).dwSize = 0x20;
        (lpData->rdh).iType = 1;
        (lpData->rdh).nCount = 0;
        (lpData->rdh).nRgnSize = 0;
        SetRect(&(lpData->rdh).rcBound,0x7fffffff,0x7fffffff,0,0);
        FUN_004169e8(param_2);
        bStack_68 = FUN_00406de8();
        uVar4 = FUN_004169e8(param_2);
        uVar4 = FUN_00406dec(uVar4);
        bStack_67 = (byte)uVar4;
        uVar4 = FUN_004169e8(param_2);
        uVar4 = FUN_00406df0(uVar4);
        bStack_66 = (byte)uVar4;
        FUN_004169e8(param_3);
        uVar8 = FUN_00406de8();
        uVar10 = (undefined3)((uint)uVar8 >> 8);
        uVar8 = FUN_00470ad4(CONCAT31(uVar10,0xff),CONCAT31(uVar10,(char)uVar8 + bStack_68));
        bStack_65 = (byte)uVar8;
        uVar4 = FUN_004169e8(param_3);
        uVar4 = FUN_00406dec(uVar4);
        uVar10 = (undefined3)(uVar4 >> 8);
        uVar8 = FUN_00470ad4(CONCAT31(uVar10,0xff),CONCAT31(uVar10,(char)uVar4 + bStack_67));
        bStack_64 = (byte)uVar8;
        uVar4 = FUN_004169e8(param_3);
        uVar4 = FUN_00406df0(uVar4);
        uVar10 = (undefined3)(uVar4 >> 8);
        uVar8 = FUN_00470ad4(CONCAT31(uVar10,0xff),CONCAT31(uVar10,(char)uVar4 + bStack_66));
        bStack_63 = (byte)uVar8;
        iStack_60 = iStack_10 + (iStack_1c + -1) * uStack_18;
        iVar6 = (**(code **)(*param_1 + 0x20))();
        if (-1 < iVar6 + -1) {
          iStack_58 = 0;
          iStack_54 = iVar6;
          do {
            iVar6 = -1;
            while (iVar7 = (**(code **)(*param_1 + 0x2c))(), iVar6 + 1 < iVar7) {
              iVar6 = iVar6 + 1;
              puVar11 = (uint *)(iStack_60 + iVar6 * 4);
              iStack_5c = iVar6;
              for (; iVar7 = (**(code **)(*param_1 + 0x2c))(), iVar6 < iVar7; iVar6 = iVar6 + 1) {
                uVar4 = FUN_00406df0(*puVar11);
                if ((bStack_68 <= (byte)uVar4) && ((byte)uVar4 <= bStack_65)) {
                  uVar4 = FUN_00406dec(*puVar11);
                  if ((bStack_67 <= (byte)uVar4) &&
                     ((((byte)uVar4 <= bStack_64 && (bVar2 = FUN_00406de8(), bStack_66 <= bVar2)) &&
                      (bVar2 <= bStack_63)))) break;
                }
                puVar11 = puVar11 + 1;
              }
              if (iStack_5c < iVar6) {
                if (uStack_70 <= (lpData->rdh).nCount) {
                  GlobalUnlock(pvStack_6c);
                  uStack_70 = uStack_70 + 100;
                  pvStack_6c = GlobalReAlloc(pvStack_6c,uStack_70 * 0x10 + 0x20,2);
                  lpData = GlobalLock(pvStack_6c);
                  if (lpData == (RGNDATA *)0x0) {
                    FUN_00403acc("Assertion failure");
                  }
                }
                iVar7 = iStack_58 + 1;
                SetRect((LPRECT)(lpData->Buffer + (lpData->rdh).nCount * 0x10),iStack_5c,iStack_58,
                        iVar6,iVar7);
                if (iStack_5c < (lpData->rdh).rcBound.left) {
                  (lpData->rdh).rcBound.left = iStack_5c;
                }
                if (iStack_58 < (lpData->rdh).rcBound.top) {
                  (lpData->rdh).rcBound.top = iStack_58;
                }
                if ((lpData->rdh).rcBound.right < iVar6) {
                  (lpData->rdh).rcBound.left = iVar6;
                }
                if ((lpData->rdh).rcBound.bottom < iVar7) {
                  (lpData->rdh).rcBound.bottom = iVar7;
                }
                pDVar1 = &(lpData->rdh).nCount;
                *pDVar1 = *pDVar1 + 1;
                if ((lpData->rdh).nCount == 2000) {
                  pHVar9 = ExtCreateRegion((XFORM *)0x0,uStack_70 * 0x10 + 0x20,lpData);
                  if (pHVar9 == (HRGN)0x0) {
                    FUN_00403acc("Assertion failure");
                  }
                  if (local_88 != (HRGN)0x0) {
                    CombineRgn(local_88,local_88,pHVar9,2);
                    DeleteObject(pHVar9);
                    pHVar9 = local_88;
                  }
                  local_88 = pHVar9;
                  (lpData->rdh).nCount = 0;
                  SetRect(&(lpData->rdh).rcBound,0x7fffffff,0x7fffffff,0,0);
                }
              }
            }
            iStack_60 = iStack_60 - uStack_18;
            iStack_58 = iStack_58 + 1;
            iStack_54 = iStack_54 + -1;
          } while (iStack_54 != 0);
        }
        pHVar9 = ExtCreateRegion((XFORM *)0x0,uStack_70 * 0x10 + 0x20,lpData);
        if (pHVar9 == (HRGN)0x0) {
          FUN_00403acc("Assertion failure");
        }
        if (local_88 != (HRGN)0x0) {
          CombineRgn(local_88,local_88,pHVar9,2);
          DeleteObject(pHVar9);
          pHVar9 = local_88;
        }
        local_88 = pHVar9;
        GlobalFree(pvStack_6c);
        SelectObject(hdc_00,pvVar5);
        DeleteDC(hdc_00);
        pvVar3 = SelectObject(hdc,pvVar3);
        DeleteObject(pvVar3);
      }
    }
    DeleteDC(hdc);
  }
  return local_88;
}

