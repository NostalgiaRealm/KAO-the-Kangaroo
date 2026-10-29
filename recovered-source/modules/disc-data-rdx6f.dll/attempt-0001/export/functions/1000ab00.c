/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000ab00 FUN_1000ab00
 * Signature and identifiers may be inferred. Body: 1000ab00-1000ab38
 * Decompiler message: 
 */

void FUN_1000ab00(void)

{
  if ((DAT_100deb60 == 1) || ((DAT_100deb60 == 0 && (DAT_100deb64 == 1)))) {
    FUN_1000ab39(0xfc);
    if (DAT_100ded24 != (code *)0x0) {
      (*DAT_100ded24)();
    }
    FUN_1000ab39(0xff);
  }
  return;
}

