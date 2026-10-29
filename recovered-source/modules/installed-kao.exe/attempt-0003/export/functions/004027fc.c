/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004027fc thunk_FUN_004a9a80
 * Signature and identifiers may be inferred. Body: 004027fc-00402800
 * Decompiler message: 
 */

void thunk_FUN_004a9a80(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  int iVar4;
  
  uVar3 = 0;
  if (DAT_00635748 != 0) {
    iVar4 = 0;
    do {
      iVar1 = DAT_0063574c + iVar4;
      if (*(int *)(DAT_0063574c + 0x5c + iVar4) != 0) {
        if (param_1 == 0) {
          (**(code **)(iVar1 + 0x20))(iVar1,1);
          if (((*(uint *)(iVar1 + 0x34) & 0x8600) == 0) || (*(int *)(iVar1 + 0x6c) < 0)) {
            thunk_FUN_00494f00(*(undefined4 *)(iVar1 + 0x3c),*(undefined4 *)(iVar1 + 0x38),
                               &DAT_0057d728,*(undefined4 *)(iVar1 + 0x44));
            uVar2 = 0;
            DAT_00632c80 = DAT_00632c80 + 1;
          }
          else {
            thunk_FUN_004a8e20(&DAT_006357b0,iVar1,DAT_00557d3c - *(int *)(iVar1 + 0x6c));
            thunk_FUN_00494f00(*(undefined4 *)(iVar1 + 0x3c),&DAT_006357b0,&DAT_0057d728,
                               *(undefined4 *)(iVar1 + 0x48));
            if ((*(byte *)(iVar1 + 0x34) & 0x10) != 0) {
              thunk_FUN_004a8a60(&DAT_006357b0,iVar1);
            }
            uVar2 = 1;
            DAT_00632c80 = DAT_00632c80 + 1;
          }
        }
        else if (((*(uint *)(iVar1 + 0x34) & 0x8600) == 0) || (*(int *)(iVar1 + 0x6c) < 0)) {
          uVar2 = 0;
        }
        else {
          uVar2 = 1;
        }
        thunk_FUN_0046d8f0(iVar1,uVar2,*(undefined1 *)(iVar1 + 0x108),param_1,0,0);
      }
      uVar3 = uVar3 + 1;
      iVar4 = iVar4 + 0x200;
    } while (uVar3 < DAT_00635748);
  }
  return;
}

