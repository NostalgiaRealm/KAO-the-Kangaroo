/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001118 thunk_FUN_10003100
 * Signature and identifiers may be inferred. Body: 10001118-1000111c
 * Decompiler message: 
 */

undefined4 thunk_FUN_10003100(void)

{
  undefined4 *puVar1;
  uint uVar2;
  
  thunk_FUN_10002bb0();
  if (DAT_10025cb8 != 0) {
    uVar2 = 0;
    if (DAT_10025cb8 != 0) {
      puVar1 = &DAT_10025e20;
      do {
        thunk_FUN_10001470();
        thunk_FUN_100013a0(uVar2);
        thunk_FUN_100021a0();
        thunk_FUN_10002e20((int)puVar1);
        puVar1[0x28] = 0;
        thunk_FUN_10003020((int)puVar1);
        thunk_FUN_10002780((int)puVar1);
        uVar2 = uVar2 + 1;
        puVar1 = puVar1 + 0xbf1;
      } while (uVar2 < DAT_10025cb8);
    }
    return 1;
  }
  return 0;
}

