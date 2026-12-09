/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401e15 thunk_FUN_004b06b0
 * Signature and identifiers may be inferred. Body: 00401e15-00401e19
 * Decompiler message: 
 */

void thunk_FUN_004b06b0(undefined4 *param_1,int param_2,int *param_3,int param_4)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int *piVar4;
  
  uVar2 = (uint)param_3;
  iVar1 = (int)param_1;
  thunk_FUN_0042ebd0(s_WorldMap_TempLoadBonuses____extr_004e0518,param_1,param_3);
  if (param_4 != 0) {
    if (param_1 == (undefined4 *)0x0) {
      param_1 = &DAT_0064522c;
      param_3 = (int *)&DAT_00647364;
      uVar3 = DAT_006473e0;
    }
    else {
      param_1 = &DAT_00647368;
      param_3 = (int *)&DAT_00644f6c;
      uVar3 = DAT_006473dc;
    }
    if (0x100 < uVar2) {
      thunk_FUN_0042ec60(s_Too_many_bonuses__count__i___004e04f4,uVar2);
    }
    if (uVar3 == uVar2) {
      uVar3 = 0;
      if (uVar2 != 0) {
        piVar4 = (int *)(param_2 + 0x10);
        do {
          iVar1 = *piVar4;
          if ((((iVar1 == 9) || (iVar1 == 10)) || (iVar1 == 7)) ||
             (((iVar1 == 4 || (iVar1 == 1)) || ((*param_3 != 0 && (iVar1 == 3)))))) {
            *(undefined1 *)((int)piVar4 + 0x19) = 1;
          }
          else {
            *(bool *)((int)piVar4 + 0x19) = (param_1[uVar3 >> 5] & 1 << ((byte)uVar3 & 0x1f)) == 0;
          }
          uVar3 = uVar3 + 1;
          piVar4 = piVar4 + 0xc;
        } while (uVar3 < uVar2);
      }
    }
    else if (uVar3 == 0) {
      if (uVar2 != 0) {
        param_2 = param_2 + 0x29;
        do {
          *(bool *)param_2 = (DAT_004d2d48 & *(uint *)(param_2 + -0x1d)) != 0;
          param_2 = param_2 + 0x30;
          uVar2 = uVar2 - 1;
        } while (uVar2 != 0);
      }
    }
    else {
      thunk_FUN_0042ec60(s_WorldMap_TempLoadBonuses___faile_004e04a8,iVar1,uVar3,uVar2);
    }
    *param_3 = 0;
  }
  DAT_004daad8 = DAT_00647404;
  DAT_0056600c = DAT_006473fc;
  DAT_00566080 = DAT_00647400;
  DAT_00566b74 = DAT_00647408;
  thunk_FUN_0042ebd0(s_Load__NumCheckpnts___i___s_004e0484,DAT_00647408,&DAT_0055a888);
  return;
}

