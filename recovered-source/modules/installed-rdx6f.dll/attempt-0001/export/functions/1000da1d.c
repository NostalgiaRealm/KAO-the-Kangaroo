/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000da1d FUN_1000da1d
 * Signature and identifiers may be inferred. Body: 1000da1d-1000dad5
 * Decompiler message: 
 */

uint * FUN_1000da1d(void)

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
  FUN_1000dbf1(DAT_100211f4,3);
  ppuVar3 = &PTR_DAT_10021200;
  do {
    FUN_1000b700(DAT_100211f4,(uint *)&DAT_10019dbc);
    ppuVar4 = ppuVar3 + 3;
    iVar2 = _strcmp(*ppuVar3,ppuVar3[3]);
    if (iVar2 != 0) {
      bVar1 = false;
    }
    FUN_1000dbf1(DAT_100211f4,3);
    ppuVar3 = ppuVar4;
  } while ((int)ppuVar4 < 0x10021230);
  if (!bVar1) {
    return DAT_100211f4;
  }
  FUN_100073e0((undefined *)DAT_100211f4);
  DAT_100211f4 = (uint *)0x0;
  return (uint *)PTR_DAT_1002120c;
}

