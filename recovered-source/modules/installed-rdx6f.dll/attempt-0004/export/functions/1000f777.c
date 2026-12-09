/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000f777 locale_callback_entry_1000f777
 * Signature and identifiers may be inferred. Body: 1000f777-1000f841
 * Decompiler message: 
 */

undefined4 locale_callback_entry_1000f777(void)

{
  int *piVar1;
  uint uVar2;
  
  if (DAT_100ded64 == 0) {
    PTR_DAT_10021bd8 = *(undefined **)PTR_PTR_10021c08;
    PTR_DAT_10021bdc = *(undefined **)(PTR_PTR_10021c08 + 4);
    PTR_DAT_10021be0 = *(undefined **)(PTR_PTR_10021c08 + 8);
    PTR_PTR_10021c08 = (undefined *)&PTR_DAT_10021bd8;
    FUN_1000f99b((int)DAT_100ded8c);
    FUN_100073e0((undefined *)DAT_100ded8c);
    DAT_100ded8c = (int *)0x0;
    return 0;
  }
  piVar1 = FUN_1000c63f(1,0x30);
  if (piVar1 != (int *)0x0) {
    uVar2 = FUN_1000f842((int)piVar1);
    if (uVar2 == 0) {
      *piVar1 = *(int *)PTR_PTR_10021c08;
      piVar1[1] = *(int *)(PTR_PTR_10021c08 + 4);
      piVar1[2] = *(int *)(PTR_PTR_10021c08 + 8);
      PTR_PTR_10021c08 = (undefined *)piVar1;
      FUN_1000f99b((int)DAT_100ded8c);
      FUN_100073e0((undefined *)DAT_100ded8c);
      DAT_100ded8c = piVar1;
      return 0;
    }
    FUN_1000f99b((int)piVar1);
    FUN_100073e0((undefined *)piVar1);
  }
  return 1;
}

