/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045acf8 FUN_0045acf8
 * Signature and identifiers may be inferred. Body: 0045acf8-0045ae26
 * Decompiler message: 
 */

int FUN_0045acf8(int *param_1,int param_2,uint param_3)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  uint uVar4;
  undefined4 *puVar5;
  uint uVar6;
  
  iVar1 = param_1[1];
  if (0x3b9ac9f4 < param_3) {
    FUN_0045ace4(param_1,1);
  }
  if ((param_3 & 7) != 0) {
    param_3 = param_3 + (8 - (param_3 & 7));
  }
  if ((param_2 < 0) || (1 < param_2)) {
    iVar2 = *param_1;
    *(undefined4 *)(iVar2 + 0x14) = 0xc;
    *(int *)(iVar2 + 0x18) = param_2;
    (**(code **)*param_1)();
  }
  puVar3 = (undefined4 *)0x0;
  for (puVar5 = *(undefined4 **)(iVar1 + 0x30 + param_2 * 4);
      (puVar5 != (undefined4 *)0x0 && ((uint)puVar5[2] < param_3)); puVar5 = (undefined4 *)*puVar5)
  {
    puVar3 = puVar5;
  }
  if (puVar5 == (undefined4 *)0x0) {
    if (puVar3 == (undefined4 *)0x0) {
      uVar6 = *(uint *)(&DAT_0047bcbc + param_2 * 4);
    }
    else {
      uVar6 = *(uint *)(&DAT_0047bcc4 + param_2 * 4);
    }
    uVar4 = 1000000000 - (param_3 + 0xc);
    if (uVar4 < uVar6) {
      uVar6 = uVar4;
    }
    while (puVar5 = (undefined4 *)FUN_0045b900(), puVar5 == (undefined4 *)0x0) {
      uVar6 = uVar6 / 2;
      if (uVar6 < 0x32) {
        FUN_0045ace4(param_1,2);
      }
    }
    *(uint *)(iVar1 + 0x48) = param_3 + 0xc + uVar6 + *(int *)(iVar1 + 0x48);
    *puVar5 = 0;
    puVar5[1] = 0;
    puVar5[2] = uVar6 + param_3;
    if (puVar3 == (undefined4 *)0x0) {
      *(undefined4 **)(iVar1 + 0x30 + param_2 * 4) = puVar5;
    }
    else {
      *puVar3 = puVar5;
    }
  }
  iVar1 = puVar5[1];
  puVar5[1] = puVar5[1] + param_3;
  puVar5[2] = puVar5[2] - param_3;
  return (int)puVar5 + iVar1 + 0xc;
}

