/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040114a thunk_FUN_0049e9d0
 * Signature and identifiers may be inferred. Body: 0040114a-0040114e
 * Decompiler message: 
 */

void thunk_FUN_0049e9d0(void)

{
  undefined4 *puVar1;
  
  if (DAT_005e3564 == 0) {
    thunk_FUN_0040b1d0(1,s_snd_Remove_004df5b4);
    puVar1 = &DAT_005e7d78;
    do {
      if ((puVar1[-0x10] != 0) && (DAT_005e3564 == 0)) {
        if (puVar1[-2] != -1) {
          thunk_FUN_0049dcd0(puVar1[-2]);
        }
        if ((undefined4 *)*puVar1 != (undefined4 *)0x0) {
          *(undefined4 *)*puVar1 = 0;
        }
        puVar1[-0x10] = 0;
      }
      puVar1 = puVar1 + 0x15;
    } while ((int)puVar1 < 0x5edfe8);
  }
  return;
}

