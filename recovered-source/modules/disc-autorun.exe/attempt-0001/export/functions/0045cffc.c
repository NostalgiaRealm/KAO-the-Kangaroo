/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045cffc FUN_0045cffc
 * Signature and identifiers may be inferred. Body: 0045cffc-0045d29b
 * Decompiler message: 
 */

undefined4 FUN_0045cffc(int param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  int iVar5;
  undefined4 uVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  int iVar10;
  uint uVar11;
  int local_3c;
  int local_38;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  uint local_20;
  int local_1c;
  int local_18;
  int local_14;
  
  iVar1 = *(int *)(param_1 + 0x1ae);
  iVar8 = *(int *)(param_1 + 0x186);
  uVar6 = *(undefined4 *)(param_1 + 0x18e);
  if (((*(int *)(param_1 + 0x110) == 0) || (*(int *)(iVar1 + 0x28) != 0)) ||
     (iVar5 = FUN_0045cd44(param_1), iVar5 != 0)) {
    if (*(int *)(iVar1 + 0x14) == 0) {
      local_2c = **(undefined4 **)(param_1 + 0x14);
      local_28 = (*(undefined4 **)(param_1 + 0x14))[1];
      local_24 = *(undefined4 *)(param_1 + 0x192);
      iVar5 = *(int *)(iVar1 + 0xc);
      uVar9 = *(uint *)(iVar1 + 8);
      local_14 = iVar1 + 0x10;
      iVar2 = *param_2;
      iVar3 = *(int *)(iVar1 + 0x3c);
      local_18 = param_1;
      for (local_3c = *(int *)(param_1 + 0x182); local_38 = 0, local_3c <= iVar8;
          local_3c = local_3c + 1) {
        if (iVar5 < 8) {
          iVar5 = FUN_0045dba4(&local_2c,uVar9,iVar5,0);
          if (iVar5 == 0) {
            return 0;
          }
          iVar5 = local_1c;
          uVar9 = local_20;
          if (7 < local_1c) goto LAB_0045d112;
          iVar10 = 1;
LAB_0045d142:
          uVar7 = FUN_0045dcb4(&local_2c,uVar9,iVar5,iVar10,iVar3);
          iVar5 = local_1c;
          uVar9 = local_20;
          if ((int)uVar7 < 0) {
            return 0;
          }
        }
        else {
LAB_0045d112:
          uVar7 = (int)uVar9 >> ((char)iVar5 - 8U & 0x1f) & 0xff;
          iVar10 = *(int *)(iVar3 + 0xd4 + uVar7 * 4);
          if (iVar10 == 0) {
            iVar10 = 9;
            goto LAB_0045d142;
          }
          uVar7 = (uint)*(byte *)(iVar3 + 0x4d4 + uVar7);
          iVar5 = iVar5 - iVar10;
        }
        iVar10 = (int)uVar7 >> 4;
        uVar7 = uVar7 & 0xf;
        if (uVar7 == 0) {
          if (iVar10 != 0xf) {
            local_38 = 1 << ((byte)iVar10 & 0x1f);
            if (iVar10 != 0) {
              if ((iVar5 < iVar10) &&
                 (iVar8 = FUN_0045dba4(&local_2c,uVar9,iVar5,iVar10), iVar5 = local_1c,
                 uVar9 = local_20, iVar8 == 0)) {
                return 0;
              }
              iVar5 = iVar5 - iVar10;
              local_38 = local_38 + ((int)uVar9 >> ((byte)iVar5 & 0x1f) & local_38 - 1U);
            }
            local_38 = local_38 + -1;
            break;
          }
          local_3c = local_3c + 0xf;
        }
        else {
          local_3c = local_3c + iVar10;
          if ((iVar5 < (int)uVar7) &&
             (iVar10 = FUN_0045dba4(&local_2c,uVar9,iVar5,uVar7), iVar5 = local_1c, uVar9 = local_20
             , iVar10 == 0)) {
            return 0;
          }
          iVar5 = iVar5 - uVar7;
          uVar11 = (int)uVar9 >> ((byte)iVar5 & 0x1f) & (1 << (sbyte)uVar7) - 1U;
          if ((int)uVar11 < *(int *)(&DAT_0047bccc + uVar7 * 4)) {
            uVar11 = *(int *)(&DAT_0047bd0c + uVar7 * 4) + uVar11;
          }
          *(short *)(iVar2 + (&DAT_0047bf98)[local_3c] * 2) = (short)uVar11 << ((byte)uVar6 & 0x1f);
        }
      }
      puVar4 = *(undefined4 **)(param_1 + 0x14);
      *puVar4 = local_2c;
      puVar4[1] = local_28;
      *(undefined4 *)(param_1 + 0x192) = local_24;
      *(uint *)(iVar1 + 8) = uVar9;
      *(int *)(iVar1 + 0xc) = iVar5;
    }
    else {
      local_38 = *(int *)(iVar1 + 0x14) + -1;
    }
    *(int *)(iVar1 + 0x14) = local_38;
    *(int *)(iVar1 + 0x28) = *(int *)(iVar1 + 0x28) + -1;
    uVar6 = 1;
  }
  else {
    uVar6 = 0;
  }
  return uVar6;
}

