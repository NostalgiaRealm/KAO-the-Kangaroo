/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004031f2 thunk_FUN_004a8810
 * Signature and identifiers may be inferred. Body: 004031f2-004031f6
 * Decompiler message: 
 */

void thunk_FUN_004a8810(void)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  
  uVar3 = 0;
  iVar2 = DAT_0063575c;
  if (DAT_00635758 != 0) {
    do {
      *(undefined1 *)(iVar2 + 0x49) = 0;
      *(undefined1 *)(iVar2 + 0x48) = 1;
      if (-1 < *(int *)(iVar2 + 0x38)) {
        if ((*(byte *)(iVar2 + 0x40) & 0x10) == 0) {
          if (*(int *)(iVar2 + 0x38) < 0) {
            thunk_FUN_0042ec60(s_ez_StopSound______s___no_sound__004dfce8,iVar2);
          }
          if (*(int *)(iVar2 + 0x44) != 0) {
            thunk_FUN_0049e950(*(undefined4 *)(iVar2 + 0x3c),0);
          }
        }
        else {
          if (*(int *)(iVar2 + 0x38) < 0) {
            thunk_FUN_0042ec60(s_ez_PlaySound______s___no_sound__004dfd10,iVar2);
          }
          if (*(int *)(iVar2 + 0x44) == 0) {
            uVar1 = thunk_FUN_0049e790(*(undefined4 *)
                                        (*(int *)(iVar2 + 0x38) * 0x10 + 0xc + DAT_006357a4),
                                       iVar2 + 0x20,iVar2 + 0x2c,iVar2 + 0x44,0);
            *(undefined4 *)(iVar2 + 0x3c) = uVar1;
          }
        }
      }
      iVar2 = iVar2 + 0x4c;
      uVar3 = uVar3 + 1;
    } while (uVar3 < DAT_00635758);
  }
  return;
}

