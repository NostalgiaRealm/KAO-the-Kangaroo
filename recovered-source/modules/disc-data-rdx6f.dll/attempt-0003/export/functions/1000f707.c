/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000f707 locale_callback_entry_1000f707
 * Signature and identifiers may be inferred. Body: 1000f707-1000f7d1
 * Decompiler message: 
 */

undefined4 locale_callback_entry_1000f707(void)

{
  int *piVar1;
  uint uVar2;
  
  if (DAT_100ded6c == 0) {
    PTR_DAT_10021bd8 = *(undefined **)PTR_PTR_10021c08;
    PTR_DAT_10021bdc = *(undefined **)(PTR_PTR_10021c08 + 4);
    PTR_DAT_10021be0 = *(undefined **)(PTR_PTR_10021c08 + 8);
    PTR_PTR_10021c08 = (undefined *)&PTR_DAT_10021bd8;
    FUN_1000f92b((int)DAT_100ded94);
    FUN_10007370((undefined *)DAT_100ded94);
    DAT_100ded94 = (int *)0x0;
    return 0;
  }
  piVar1 = FUN_1000c5cf(1,0x30);
  if (piVar1 != (int *)0x0) {
    uVar2 = FUN_1000f7d2((int)piVar1);
    if (uVar2 == 0) {
      *piVar1 = *(int *)PTR_PTR_10021c08;
      piVar1[1] = *(int *)(PTR_PTR_10021c08 + 4);
      piVar1[2] = *(int *)(PTR_PTR_10021c08 + 8);
      PTR_PTR_10021c08 = (undefined *)piVar1;
      FUN_1000f92b((int)DAT_100ded94);
      FUN_10007370((undefined *)DAT_100ded94);
      DAT_100ded94 = piVar1;
      return 0;
    }
    FUN_1000f92b((int)piVar1);
    FUN_10007370((undefined *)piVar1);
  }
  return 1;
}

