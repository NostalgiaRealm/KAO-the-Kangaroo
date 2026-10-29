/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004480d4 reviewed_launcher_004480d4
 * Signature and identifiers may be inferred. Body: 004480d4-00448178
 * Decompiler message: 
 */

void reviewed_launcher_004480d4(int *param_1,char param_2)

{
  int *piVar1;
  int *piVar2;
  byte extraout_DL;
  int iVar3;
  int iVar4;
  
  piVar1 = FUN_004031a4(param_1,param_2);
  FUN_00402e44((int *)piVar1[0x1d]);
  FUN_00402e44((int *)piVar1[0x1f]);
  FUN_00402e44((int *)piVar1[0x1e]);
  FUN_00402e44((int *)piVar1[0x12]);
  FUN_00402e44((int *)piVar1[0x11]);
  FUN_00402e44((int *)piVar1[0x10]);
  FUN_00402e44((int *)piVar1[9]);
  FUN_00402e44((int *)piVar1[10]);
  FUN_00402e44((int *)piVar1[0x1c]);
  if ((piVar1[0x13] != 0) && (iVar3 = *(int *)(piVar1[0x13] + 8), -1 < iVar3 + -1)) {
    iVar4 = 0;
    do {
      piVar2 = (int *)FUN_0040f860((undefined4 *)piVar1[0x13],iVar4);
      FUN_00402e44(piVar2);
      iVar4 = iVar4 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  FUN_00402e44((int *)piVar1[0x13]);
  FUN_00448354((int)piVar1);
  FUN_00414320(piVar1,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00403194(piVar1);
  }
  return;
}

