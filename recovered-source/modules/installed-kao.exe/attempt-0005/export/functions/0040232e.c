/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040232e thunk_FUN_0046a650
 * Signature and identifiers may be inferred. Body: 0040232e-00402332
 * Decompiler message: 
 */

void thunk_FUN_0046a650(void)

{
  uint uVar1;
  uint uVar2;
  
  if (DAT_0055b07c != 0) {
    if (DAT_00566058 != '\0') {
      thunk_FUN_0045ada0(&DAT_00565a40,&DAT_0056602c,DAT_00566044,(float)DAT_00566040,DAT_0056604c,
                         (float)DAT_00566048,DAT_00566050,DAT_00566054);
    }
    if (DAT_0056607c._2_1_ != '\0') {
      uVar2 = DAT_00566068;
      if (DAT_00578d6c <= DAT_00566068) {
        uVar2 = (DAT_00566068 - DAT_00578d70) % (DAT_00578d6c - DAT_00578d70) + DAT_00578d70;
      }
      uVar1 = DAT_00566068 + 1;
      if (DAT_00578d6c <= uVar1) {
        uVar1 = (uVar1 - DAT_00578d70) % (DAT_00578d6c - DAT_00578d70) + DAT_00578d70;
      }
      thunk_FUN_0045ada0(&DAT_00566a50,&DAT_0056606c,0,(float)uVar2,0,(float)uVar1,DAT_00566028,4);
    }
  }
  return;
}

