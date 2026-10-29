// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00403161

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00469380(undefined4 param_1,float param_2,undefined4 param_3)

{
  float fVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int unaff_retaddr;
  
  FUN_004b3b20();
  if (DAT_00578de0 != 0) {
    if (*(int *)(*(int *)(DAT_00578de0 + 0x19c) + 0x3d0) == 0) {
      param_1 = DAT_00578d24;
      param_3 = DAT_00578d2c;
      fVar1 = *(float *)(*(int *)(DAT_00578de0 + 0x19c) + 0x3d4);
      if (DAT_00578dec == 0) {
        _DAT_00566b98 = fVar1 + fVar1 + DAT_00578d28;
      }
      else {
        _DAT_00566b98 = DAT_00578d28 - (fVar1 + fVar1);
      }
      _DAT_00566b94 = DAT_00578d24;
      _DAT_00566b9c = DAT_00578d2c;
      param_2 = _DAT_00566b98;
      iVar3 = thunk_FUN_00425240(&stack0x00000010,0x80,&param_1,fVar1,0x15);
      if (iVar3 == 0) {
        return;
      }
      piVar4 = (int *)&stack0x00000028;
      do {
        iVar2 = *piVar4;
        if ((iVar2 != 0) && ((*(uint *)(iVar2 + 0x34) & 0x8000) != 0)) {
          thunk_FUN_004ab700(iVar2,0x3f800000,0x3f800000,0x3e4ccccd,0x3f800000,0x8000,1);
        }
        piVar4 = piVar4 + 9;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
    else {
      iVar3 = thunk_FUN_00424840(DAT_00578de0,&stack0x00000000,0x15);
      if (iVar3 == 0) {
        return;
      }
      if ((unaff_retaddr != 0) && ((*(uint *)(unaff_retaddr + 0x34) & 0x8000) != 0)) {
        thunk_FUN_004ab700(unaff_retaddr,0x3f800000,0x3f800000,0x3e4ccccd,0x3f800000,0x8000,1);
      }
    }
    DAT_00578d20 = 0;
    DAT_00578d1c._0_2_ = 0;
    DAT_00578d7c = 2;
    *(undefined4 *)(DAT_00578de0 + 0x10c) = 1;
    thunk_FUN_004ab700(DAT_00578de0,0x3f800000,0x3f800000,0x3e4ccccd,0x3f800000,0,1);
    *(undefined4 *)(DAT_00578de0 + 0x60) = 0;
    DAT_004daad0 = DAT_004daad0 + -100;
    DAT_00578de0 = 0;
    if (DAT_004daad0 < 1) {
      DAT_004daad0 = 0;
      DAT_00566998 = 999999;
      thunk_FUN_0042ebd0(s___4i__Hurt_004db0c8,DAT_00557d3c);
    }
    DAT_00578de0 = 0;
    DAT_005661c0 = 0;
  }
  return;
}


