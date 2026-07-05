func.func @main() {
  %c1 = "tinymath.constant"() {value = 3.5 : f32} : () -> f32
  %c2 = "tinymath.constant"() {value = 2.0 : f32} : () -> f32
  %c3 = "tinymath.constant"() {value = 10.0 : f32} : () -> f32

  %sum = "tinymath.add"(%c1, %c2) : (f32, f32) -> f32
  
  %prod = "tinymath.mul"(%sum, %c2) : (f32, f32) -> f32

  %final = "tinymath.add"(%prod, %c3) : (f32, f32) -> f32

  "tinymath.print"(%final) : (f32) -> ()

  return
}