/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043e918 reviewed_launcher_0043e918
 * Signature and identifiers may be inferred. Body: 0043e918-0043ec5d;0043ec82-0043ed78;0043edc2-0043ee44
 * Decompiler message: 
 */

void reviewed_launcher_0043e918(undefined4 *param_1,UINT *param_2)

{
  bool bVar1;
  undefined4 uVar2;
  int *piVar3;
  int iVar4;
  ULONG_PTR UVar5;
  UINT UVar6;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  int iVar7;
  int iVar8;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  uint *puStack_34;
  int *piStack_30;
  UINT UStack_2c;
  UINT UStack_28;
  UINT UStack_24;
  HDC pHStack_20;
  int iStack_1c;
  int *piStack_18;
  char cStack_11;
  int *piStack_10;
  HMENU pHStack_c;
  undefined4 *puStack_8;
  
  puStack_44 = &stack0xfffffffc;
  puStack_34 = (uint *)0x0;
  puStack_48 = &LAB_0043ee45;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  UVar6 = *param_2;
  puStack_8 = param_1;
  if ((int)UVar6 < 0x112) {
    if (UVar6 == 0x111) {
      iVar7 = param_1[2];
      puStack_44 = &stack0xfffffffc;
      if (-1 < iVar7 + -1) {
        iVar8 = 0;
        puStack_44 = &stack0xfffffffc;
        do {
          iVar4 = FUN_0040f860(puStack_8,iVar8);
          bVar1 = FUN_0043dd5c(iVar4);
          if (bVar1) goto LAB_0043ee2f;
          iVar8 = iVar8 + 1;
          iVar7 = iVar7 + -1;
        } while (iVar7 != 0);
      }
    }
    else if (UVar6 == 0x2b) {
      UStack_28 = param_2[2];
      iVar7 = param_1[2];
      puStack_44 = &stack0xfffffffc;
      if (-1 < iVar7 + -1) {
        iVar8 = 0;
        puStack_44 = &stack0xfffffffc;
        do {
          iVar4 = FUN_0040f860(puStack_8,iVar8);
          piStack_10 = (int *)FUN_0043dcbc(iVar4);
          if (piStack_10 != (int *)0x0) {
            piStack_18 = FUN_004177c8((int *)&PTR_FUN_0042789c,'\x01',extraout_ECX);
            *in_FS_OFFSET = &stack0xffffffa8;
            iStack_1c = SaveDC(*(HDC *)(UStack_28 + 0x18));
            uVar2 = *in_FS_OFFSET;
            *in_FS_OFFSET = &stack0xffffff9c;
            FUN_00417fa4(piStack_18,*(int *)(UStack_28 + 0x18));
            FUN_00417e44((int)piStack_18);
            FUN_0043f0e8(piStack_10,(int)piStack_18,(undefined4 *)(UStack_28 + 0x1c),
                         CONCAT22((short)(UStack_28 >> 0x10),*(undefined2 *)(UStack_28 + 0x10)));
            *in_FS_OFFSET = uVar2;
            FUN_00417fa4(piStack_18,0);
            RestoreDC(*(HDC *)(UStack_28 + 0x18),iStack_1c);
            return;
          }
          iVar8 = iVar8 + 1;
          iVar7 = iVar7 + -1;
          piStack_10 = (int *)0x0;
        } while (iVar7 != 0);
        piStack_10 = (int *)0x0;
      }
    }
    else if (UVar6 == 0x2c) {
      UStack_2c = param_2[2];
      iVar7 = param_1[2];
      puStack_44 = &stack0xfffffffc;
      if (-1 < iVar7 + -1) {
        iVar8 = 0;
        puStack_44 = &stack0xfffffffc;
        do {
          iVar4 = FUN_0040f860(puStack_8,iVar8);
          piStack_10 = (int *)FUN_0043dcbc(iVar4);
          if (piStack_10 != (int *)0x0) {
            pHStack_20 = GetWindowDC((HWND)puStack_8[4]);
            *in_FS_OFFSET = &stack0xffffffa8;
            piStack_18 = FUN_004177c8((int *)&PTR_FUN_0042789c,'\x01',extraout_ECX_00);
            *in_FS_OFFSET = &stack0xffffff9c;
            iStack_1c = SaveDC(pHStack_20);
            *in_FS_OFFSET = &stack0xffffff90;
            FUN_00417fa4(piStack_18,(int)pHStack_20);
            FUN_00417e44((int)piStack_18);
            piVar3 = (int *)(UStack_2c + 0x10);
            FUN_0043c59c(piStack_10,piStack_18,(int *)(UStack_2c + 0xc),piVar3);
            *in_FS_OFFSET = piVar3;
            FUN_00417fa4(piStack_18,0);
            RestoreDC(pHStack_20,iStack_1c);
            return;
          }
          iVar8 = iVar8 + 1;
          iVar7 = iVar7 + -1;
          piStack_10 = (int *)0x0;
        } while (iVar7 != 0);
        piStack_10 = (int *)0x0;
      }
    }
    else if (UVar6 == 0x53) {
      UStack_24 = param_2[2];
      iVar7 = param_1[2];
      puStack_44 = &stack0xfffffffc;
      if (-1 < iVar7 + -1) {
        iVar8 = 0;
        puStack_44 = &stack0xfffffffc;
        do {
          piVar3 = (int *)FUN_0040f860(puStack_8,iVar8);
          iVar4 = (**(code **)(*piVar3 + 0x34))();
          if (iVar4 == *(int *)(UStack_24 + 0xc)) {
            iVar4 = FUN_0040f860(puStack_8,iVar8);
            piStack_10 = *(int **)(iVar4 + 0x28);
          }
          else {
            iVar4 = FUN_0040f860(puStack_8,iVar8);
            piStack_10 = (int *)FUN_0043dcbc(iVar4);
          }
          if (piStack_10 != (int *)0x0) {
            piVar3 = (int *)FUN_0040f860(puStack_8,iVar8);
            UVar5 = FUN_0043dcec(piVar3,*(int *)(UStack_24 + 8),'\x01');
            if (UVar5 == 0) {
              piVar3 = (int *)FUN_0040f860(puStack_8,iVar8);
              UVar5 = FUN_0043dcec(piVar3,*(int *)(UStack_24 + 0xc),'\0');
            }
            iVar7 = *(int *)(*(int *)PTR_DAT_0047cdc4 + 0x60);
            if (iVar7 != 0) {
              if (UVar5 == 0) {
                UVar5 = *(ULONG_PTR *)(iVar7 + 0x150);
              }
              if ((*(byte *)(iVar7 + 0x210) & 8) == 0) {
                FUN_0044a860(*(int *)PTR_DAT_0047cc8c,UVar5);
              }
              else {
                FUN_0044a86c(*(int *)PTR_DAT_0047cc8c,8,UVar5);
              }
            }
            goto LAB_0043ee2f;
          }
          iVar8 = iVar8 + 1;
          iVar7 = iVar7 + -1;
        } while (iVar7 != 0);
      }
    }
  }
  else if (UVar6 == 0x117) {
    iVar7 = param_1[2];
    puStack_44 = &stack0xfffffffc;
    if (-1 < iVar7 + -1) {
      iVar8 = 0;
      puStack_44 = &stack0xfffffffc;
      do {
        piVar3 = (int *)FUN_0040f860(puStack_8,iVar8);
        uVar2 = FUN_0043dd78(piVar3);
        if ((char)uVar2 != '\0') goto LAB_0043ee2f;
        iVar8 = iVar8 + 1;
        iVar7 = iVar7 + -1;
      } while (iVar7 != 0);
    }
  }
  else if (UVar6 == 0x11f) {
    cStack_11 = (*(byte *)((int)param_2 + 6) & 0x10) != 0;
    iVar7 = param_1[2];
    puStack_44 = &stack0xfffffffc;
    if (-1 < iVar7 + -1) {
      iVar8 = 0;
      puStack_44 = &stack0xfffffffc;
      piVar3 = piStack_10;
      do {
        piStack_10 = piVar3;
        if (cStack_11 == '\x01') {
          if ((HMENU)param_2[2] == (HMENU)0x0) {
            pHStack_c = (HMENU)0xffffffff;
          }
          else {
            pHStack_c = GetSubMenu((HMENU)param_2[2],(uint)(ushort)param_2[1]);
          }
        }
        else {
          pHStack_c = (HMENU)(uint)(ushort)param_2[1];
        }
        iVar4 = FUN_0040f860(puStack_8,iVar8);
        piStack_10 = (int *)FUN_0043dcbc(iVar4);
        if (piStack_10 != (int *)0x0) {
          FUN_00429718(*(undefined4 **)((int)piStack_10 + 0x4c),(int *)&puStack_34);
          FUN_0044ab58(*(int **)PTR_DAT_0047cc8c,puStack_34);
          goto LAB_0043ee2f;
        }
        iVar8 = iVar8 + 1;
        iVar7 = iVar7 + -1;
        piVar3 = (int *)0;
      } while (iVar7 != 0);
    }
    FUN_0044ab58(*(int **)PTR_DAT_0047cc8c,(uint *)0x0);
  }
  else {
    puStack_44 = &stack0xfffffffc;
    if ((UVar6 == 0x120) && (iVar7 = param_1[2], puStack_44 = &stack0xfffffffc, -1 < iVar7 + -1)) {
      iVar8 = 0;
      puStack_44 = &stack0xfffffffc;
      do {
        piStack_30 = (int *)FUN_0040f860(puStack_8,iVar8);
        UVar6 = (**(code **)(*piStack_30 + 0x34))();
        if ((UVar6 == param_2[2]) || (iVar4 = FUN_0043dcbc((int)piStack_30), iVar4 != 0)) {
          FUN_0043e508(piStack_30,(int)param_2);
          goto LAB_0043ee2f;
        }
        iVar8 = iVar8 + 1;
        iVar7 = iVar7 + -1;
      } while (iVar7 != 0);
    }
  }
  UVar6 = DefWindowProcA((HWND)puStack_8[4],*param_2,param_2[1],param_2[2]);
  param_2[3] = UVar6;
LAB_0043ee2f:
  *in_FS_OFFSET = uStack_4c;
  puStack_44 = &LAB_0043ee4c;
  puStack_48 = (undefined1 *)0x43ee44;
  FUN_00403ae8((int *)&puStack_34);
  return;
}

