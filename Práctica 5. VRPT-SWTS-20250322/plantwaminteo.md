Problema tiene 2 fases

1. Recolecion
  * deposito salen veiculos a unasz zonas con unas demandas a visiraar
  * Se llevan a los vertederos instalando trasferencais intermedias y vuelven a los depos vacion

  * Consturc solve apra N veiculos con N desconocido
  > Se comprueba Si la capaciadad peude entarr en el camion demand <= CV.capacity
  > se va a la zona de menor distancia en tiempo (Tipopo(suma(zonaN) + transfer + vuelta_depo <= CV.tiempo))
  CV.P [void|0|         ]  siendo el primer elto vacio y el 0 la asalida del depo
  Si las enteriores condiciones e cumplen se inserta el el vector
  CV.P [void|0|Zona5|   ]
  si no cumpple la capaciad va la zona de transferencia (descargamas) CV.capacytu = full
  CV.P [void|0|Zona5|transfeer1| ]
  si estamos en transfer miramos tiempo se otra zona y comprobamos


  Cada zona tiene la demanda y a la distancia qeu se necuentea
  Cada CV debe trabajar las mismas horas (metaheuristica)

  En la pociion vacia se le caba añadiendo el numero de subrutas (dada por los puntos de trasferencia) (el final sera un pto de transfe y el regreso al depo)
  Tenemos el ulmismo CV.P para cada camion
  El tiempo de computa en base a la diastancai y la velocidad del camipon
  ```ejemplo
  CVP1 [void|0|5|9|TR1|2|tr2|0]
  ```

  GRASP  LNR elige de los N nodso mas cercano (Hacer voraz, pero en vez de elegir el mas cercano elige de manera aleatoria los N vecinos más cercamos del vertor LNR de tamaño 2, y construye el camno en el vector de solucion.)
2. Trasnporte
  * Una vez se llenan las zonas de trnasfer se llevan al vertederos

  > Tenemos una tupra de (Dh, trN, taoh) Dh:cantidad qeu se deposita en cada llegada de un CV, trn: zona de tranferencia, taoh

3. Informe
Detalles de implpementacion y tablas con los detalles

Voraz una vez GRASP varias veces y comentarlas

Multiarranqeu 

best_solve
while (itar <= N>) {
  solve <- grasp.construction(),
  s' <- Random VND(S),
  update(best_solve),

  if((no_mejora >= 100) {
    break
  })
}

/*
eg:
tenemos 5 busqeudas diferentes
  Vartos indice.size = 5 todas a true
Random_VMD {
  Rand number of vertos
  
  buscamos vecina y compobamos si es mejorq eu la qeu tengo
  index_of_choice = false

  elegimos otro ondeic
  si mejora el optiomo local sesactivo el nuevo y reactivo todo lo que esta a cero ecepto el nuevo elelemto optimo local
  si la opcion elegida no es optima desactivamos esa opcion.

  en el momento que no se pueda mejorar mas // todo el vector = false return solution
}

 Generar con grasp y mejorar 



inter rute eval muve 

pera cada 