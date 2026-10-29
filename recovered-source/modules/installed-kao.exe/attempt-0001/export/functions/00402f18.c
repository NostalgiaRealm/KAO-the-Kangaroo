/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402f18 thunk_FUN_004a9390
 * Signature and identifiers may be inferred. Body: 00402f18-00402f1c
 * Decompiler message: 
 */

void thunk_FUN_004a9390(int param_1)

{
  int iVar1;
  undefined1 uVar2;
  int iVar3;
  undefined4 uVar4;
  uint uStack_4;
  
  iVar3 = 0;
  uStack_4 = 0;
  if (DAT_00635740 != 0) {
    do {
      iVar1 = iVar3 + DAT_00635744;
      if (*(int *)(iVar3 + 0x5c + DAT_00635744) != 0) {
        if (param_1 == 0) {
          (**(code **)(iVar1 + 0x20))(iVar1,1);
          if (((*(uint *)(iVar1 + 0x34) & 0x8600) == 0) || (*(int *)(iVar1 + 0x6c) < 0)) {
            thunk_FUN_00494f00(*(undefined4 *)(iVar1 + 0x3c),*(undefined4 *)(iVar1 + 0x38),
                               &DAT_0057d728,*(undefined4 *)(iVar1 + 0x44));
            if ((*(byte *)(iVar1 + 0x34) & 0x10) != 0) {
              thunk_FUN_004a8a60(&DAT_006357b0,iVar1);
            }
            uVar4 = 0;
            DAT_00632c80 = DAT_00632c80 + 1;
          }
          else {
            thunk_FUN_004a8e20(&DAT_006357b0,iVar1,DAT_00557d3c - *(int *)(iVar1 + 0x6c));
            thunk_FUN_00494f00(*(undefined4 *)(iVar1 + 0x3c),&DAT_006357b0,&DAT_0057d728,
                               *(undefined4 *)(iVar1 + 0x48));
            DAT_00632c80 = DAT_00632c80 + 1;
            uVar4 = 1;
          }
        }
        else if (((*(uint *)(iVar1 + 0x34) & 0x8600) == 0) || (*(int *)(iVar1 + 0x6c) < 0)) {
          uVar4 = 0;
        }
        else {
          uVar4 = 1;
        }
        if (*(int *)(iVar1 + 0x108) < 0) {
          uVar2 = __ftol();
        }
        else {
          uVar2 = *(undefined1 *)(iVar1 + 0x108);
        }
        thunk_FUN_0046d8f0(iVar1,uVar4,uVar2,param_1,0,0);
      }
      uStack_4 = uStack_4 + 1;
      iVar3 = iVar3 + 0x200;
    } while (uStack_4 < DAT_00635740);
  }
  return;
}

