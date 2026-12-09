/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000d9ad FUN_1000d9ad
 * Signature and identifiers may be inferred. Body: 1000d9ad-1000da65
 * Decompiler message: 
 */

uint * FUN_1000d9ad(void)

{
  bool bVar1;
  int iVar2;
  undefined **ppuVar3;
  undefined **ppuVar4;
  
  bVar1 = true;
  if (DAT_100211f4 == (uint *)0x0) {
    DAT_100211f4 = _malloc(0x351);
  }
  *(undefined1 *)DAT_100211f4 = 0;
  FUN_1000db81(DAT_100211f4,3);
  ppuVar3 = &PTR_DAT_10021200;
  do {
    FUN_1000b690(DAT_100211f4,(uint *)&DAT_10019dbc);
    ppuVar4 = ppuVar3 + 3;
    iVar2 = _strcmp(*ppuVar3,ppuVar3[3]);
    if (iVar2 != 0) {
      bVar1 = false;
    }
    FUN_1000db81(DAT_100211f4,3);
    ppuVar3 = ppuVar4;
  } while ((int)ppuVar4 < 0x10021230);
  if (!bVar1) {
    return DAT_100211f4;
  }
  FUN_10007370((undefined *)DAT_100211f4);
  DAT_100211f4 = (uint *)0x0;
  return (uint *)PTR_DAT_1002120c;
}

