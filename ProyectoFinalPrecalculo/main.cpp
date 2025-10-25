#include <graphics.h>
#include <sstream>
#include <iostream>
#include <string.h>
#include <conio.h> 
#include <cmath>
#include <fstream>
#include "utils.cpp"
#include "constantes.cpp"   
using namespace std; 

//1
void funcion_de_grafica();
void pintarPlano();
void menu_funciones(Plano);
void menu_punto(Plano);
void menu_recta(Plano);
void menu_interseccion(Plano);
//2
void funcion_formula_general();
//funciones extras
void decimales_a_fraccion(float res);
//3
void division_sintetica();
//4
void completarCuadrado(double a, double b, double c);
void trinomio_cuadrado_perfecto();
//5 
void comportamiento_final();
//variables generales
int selector=0;
float num, num1, num2;

int main(){	
	do{
		system("cls");
		cout<<"\n\tFunciones De Precalculo\n\n";
		cout<<"\t1 = Formula Cuadratica\n";
		cout<<"\t2 = Funciones del Plano Cartesiano\n";
		cout<<"\t3 = Division Sintetica\n";
		cout<<"\t4 = Trinomio Cuadrado Perfecto\n";// clasificacion de numeros --Belen
		cout<<"\t5= Comportamiento Final de un Polinonio\n";//division sintetica|| --Jose
		cout<<"\t0= Salir del Programa\n";
		cout<<"\tOpcion: ";cin>>selector;
		switch(selector){
			case 1: 
				funcion_formula_general();
			break;
			case 2: 
				funcion_de_grafica();
			break;
			case 3: 
				division_sintetica();
			break;
			case 4: 
				trinomio_cuadrado_perfecto();
			break;
			case 5:
				comportamiento_final();
			break;
			default:
				if(selector>5){
					cout<<"\nOpcion Fuera del rango especificado\n";
					system("pause>null");
				}else if(selector==0){
					cout<<"\nFin del Programa\n";
				}
		}
	}while(selector!=0);
		
	system("pause>null");
    return 0;
}

//Plano cartesiano
void funcion_de_grafica(){
    int eleccion;
    Plano plano(ancho, alto, k);
    do {
        system("cls");
        cout << "\t\t\tMETODO GRAFICO " << endl;
        cout << "\t1=Ver Grafico" << endl;
        cout << "\t2=Ingresar Datos a la grafica" << endl; 
        cout << "\t3=Limpiar Grafica" << endl;
        cout << "\t4=Ingresar sistema de ecuaciones" << endl;
        cout << "\t0=Salir" << endl<<"\t";
        cin >> eleccion;
        switch(eleccion) {
            case 1:
                initwindow(ancho, alto); 
                pintarPlano();
                break;
            case 2:
                menu_funciones(plano); 
                break;
            case 3:
                cleardevice();
                pintarPlano();
                break;
            case 4:
                menu_interseccion(plano);
                break;
            default:
                if(eleccion>4){
                	cout<<"\n\nNumero Fuera del Rango\n";
                }else if(eleccion==0){
                	main();
                }; break;
        }

    } while(eleccion != 0);
    closegraph();
}

void pintarPlano() {
    Plano plano = Plano(ancho, alto, k);
	Punto p1 = Punto(plano.posX(-ancho / 2 * k), plano.posY(0));
    Punto p2 = Punto(plano.posX(ancho / 2 * k), plano.posY(0));
    Punto p3 = Punto(plano.posX(0), plano.posY(-alto / 2 * k));
    Punto p4 = Punto(plano.posX(0), plano.posY(alto / 2 * k));
// Líneas del plano
    setcolor(LIGHTRED);     //ver el color
    plano.pintar_lineas(-ancho / 2 * k, ancho / 2 * k, true); 
    plano.pintar_lineas(-alto / 2 * k, alto / 2 * k, false);
// Líneas del eje
    setcolor(WHITE);
    line((int)p1.getX(), (int)p1.getY(), (int)p2.getX(), (int)p2.getY()); 
    line((int)p3.getX(), (int)p3.getY(), (int)p4.getX(), (int)p4.getY());
}

void menu_funciones(Plano plano) {
    int eleccion;
    do {
        system("cls");
        cout << "\t\tFUNCIONES" << endl;
        cout << "\t1=Punto" << endl;
        cout << "\t2=Recta" << endl;
        cout << "\t0=Volver" << endl;
        cin >> eleccion;
        switch(eleccion) {
            case 1:
                menu_punto(plano);
                break;
            case 2:
                menu_recta(plano);
                break;
            default:
                break;
        }
    } while(eleccion != 0);
}

void menu_punto(Plano p) {
    float x, y;
    int color;    //cambiat porque camvio 
    int opcion;
    do {
        system("cls");
        cout<<"\n\nNota: Si el numero es fracionario, convertirlo a decimal, por favor"<<endl;
        cout << "\n\tPUNTO" << endl;
        cout << "Punto (x, y)" << endl;
        cout << "Valor de X: ";
        cin >> x;
        cout << "Valor de Y: ";
        cin >> y;
        cout << " Color: ";
        cin >> color;
        p.pintar_punto(Punto(x, y), color);
        cout << "Ingrese 0 para regrear a menu: ";
        cin >> opcion;
    } while (opcion != 0);
}

void menu_recta(Plano p) {
    float m, b;
    int color;
    int opcion;
    do {
        system("cls");
        cout<<"\n\nNota: Si el numero es fracionario, convertirlo a decimal, por favor"<<endl;
        cout << "\n\tMENU RECTA" << endl;
        cout << " y = mx + b " << endl;
        cout << "Valor de m: ";
        cin >> m;
        cout << "Valor de b: ";
        cin >> b;
        cout << " Color: ";
        cin >> color;
        p.pintar_recta(m, b, color);
        cout << "Ingrese 0 para regresar: ";
        cin >> opcion;

    } while (opcion != 0);
}

void menu_interseccion(Plano p) {
    float m1, b1, m2, b2;
    int opcion;
    do {
        system("cls");
        cout<<"\n\nNota: Si el numero es fracionario, convertirlo a decimal, por favor"<<endl;
        cout << "\n\tSISTEMA DE ECUACIONES" << endl;
        cout << "Ingrese la primera ecuacion lineal de la forma: y = m1x + b1" << endl;
        cout << "Valor de m1: ";
        cin >> m1;
        cout << "Valor de b1: ";
        cin >> b1;
        cout << "Ingrese la segunda ecuacion lineal de la forma: y = m2x + b2" << endl;
        cout << "Valor de m2: ";
        cin >> m2;
        cout << "valor de b2: ";
        cin >> b2;
        p.pintar_recta(m1, b1, YELLOW); //ver colores
        p.pintar_recta(m2, b2, YELLOW);
        p.pintar_interseccion(m1, b1, m2, b2);
        cout << "Ingrese 0 para regresar: ";
        cin >> opcion;
    } while (opcion != 0);
}

//formula general
void funcion_formula_general(){
	float a,b,c,raices, res1, res2, opc, opc1;	
	do{
	cout<<"\n\n\tNota: Si el numero es fraccionario, convertirlo a decimal, por favor"<<endl;
	cout<<"\n\tFormula = -b(sqrt(b^2-4AC))/2a\n";
	cout<<"Ingrese el Valor de a: ";cin>>a;
	cout<<"Ingrese el Valor de b: ";cin>>b;
	cout<<"Ingrese el Valor de c: ";cin>>c;
	raices = (b*b)-(4*a*c);
	if(raices >= 0) {
		res1=((-b+(sqrt(raices)))/(2*a)); 
		res2=((-b-(sqrt(raices)))/(2*a));
		if(res1==res2){
			cout<<"\n\tResultados"<<endl;
			cout<<"Valor de X1 y X2 = "<<res1;
		}else{
			cout<<"\n\tResultados"<<endl;
			cout<<"\nValor de X1 = "<<res1<<"\nValor de X2 = "<<res2;
		}
		
	}else if (raices < 0){
		cout<<"\nResolver por otro metodo (La raiz es 0 o el numero negativo no se puede operar)\n";
	}
	cout<<"\n\n\tDesea Regresar al Menu\nSI=0\tNO=1\nOpcion: ";cin>>opc;
	}while(opc!=0);
}

//division sintetica
void division_sintetica(){
	//variables
    int cant;//cantidad de terminos del polinomio
    double divisor/*termino x-c*/,multi;

    cout<<"\n\n\tNota: Si el divisor es fraccion, convertirlo a decimal, por favor"<<endl;
    cout<<endl;
    //ingresando de que cantidad es el polinomio y almacenandolo
    cout<<"De cuantos terminos es su polinomio: ";cin>>cant;

    //creando arrays dinamicos (de la cantidad que definio el usuario)
    double coeficientes[cant];//array dinamico para los coeficientes
    double residuos[cant];//array dinamico para los residuos 

    for (int a = 0; a < cant; a+=1)//creando ciclo for en donde sea menor a la cantidad que definio el usuario
    {
        //ingresando los coeficientes del polinomio de mayor a menor y almacenandolo 
        cout<<"Ingrese los coeficientes del polinomio (de forma descedente): ";cin>>coeficientes[a];
    }
    cout<<endl;

    //ingresando el divisor y almacenandolo 
    cout<<"Ingrese el divisor (recuerde que es x-c): ";cin>>divisor;
    cout<<endl;

    multi=divisor*-1;//haciendo el cambio de signo en el divisor 

    residuos[0]=coeficientes[0];//bajando directamente el primer termino
    
    for (int a = 0; a < cant; a+=1)
    {
        //calculando los siguientes terminos 
        residuos[a]=(residuos[a-1]*multi)+coeficientes[a];
        /*el residuo es igual a la multiplicacion del divisor y el actual coeficiente mas el
        siguiente coeficiente*/
    }
    
    //mostrando los resultados
    cout<<"Resultados"<<endl;
    //resultados del coeficiente
    cout<<"Coeficientes restantes: [";
    for (int a = 0; a < cant-1; a++)//todos los coeficientes, menos el ultimo valor del array 
    {
        cout<<residuos[a]<<" ";
    }
    cout<<"]"<<endl;

    cout<<"Residuo: "<<residuos[cant-1]<<endl;//el ultimo valor del array
    
    system ("pause");
    main();
}

//4 trinnimio cuadrado perfecto

void trinomio_cuadrado_perfecto(){
	double a, b, c;
	
	cout << "\n\n=== TRINOMIO CUADRADO PERFECTO ===\n\n";
	cout << "Ingresa el valor de a: ";
	cin >> a;
	cout << "Ingresa el valor de b: ";
	cin >> b;
	cout << "Ingresa el valor de c: ";
	cin >> c;
	
	completarCuadrado(a, b, c);
}

void completarCuadrado(double a, double b, double c){
	ofstream archivo("pasos.txt");
	if (!archivo.is_open()) {
		cout << "Error al crear el archivo pasos.txt\n";
		return;
	}
	
	archivo << "=== Procedimiento para Completar el Cuadrado ===\n\n";
	archivo << "Trinomio: " << a << "x² + " << b << "x + " << c << "\n\n";
	
	if (a == 0) {
		cout << "?? No es un trinomio cuadrático (a = 0)\n";
		archivo << "?? No es un trinomio cuadrático (a = 0)\n";
		archivo.close();
		return;
	}
	
	double b_div_a = b / a;
	double mitad = b_div_a / 2.0;
	double termino = mitad * mitad;
	double constante = c - a * termino;
	
	archivo << "1) Factorizamos a:\n";
	archivo << "   " << a << "(x² + (" << b_div_a << ")x) + " << c << "\n\n";
	
	archivo << "2) Mitad del coeficiente de x: (" << b_div_a << " / 2)² = " << termino << "\n\n";
	
	archivo << "3) Sumamos y restamos ese término:\n";
	archivo << "   " << a << "(x² + " << b_div_a << "x + " << termino << " - " << termino << ") + " << c << "\n\n";
	
	archivo << "4) Agrupamos los primeros tres términos:\n";
	archivo << "   " << a << "[(x + " << mitad << ")² - " << termino << "] + " << c << "\n\n";
	
	archivo << "5) Simplificamos:\n";
	archivo << "   " << a << "(x + " << mitad << ")² + " << constante << "\n\n";
	
	if (fabs(constante) < 0.0001)
		archivo << "? Es un trinomio cuadrado perfecto exacto.\n";
	else
		archivo << "?? No es un trinomio cuadrado perfecto exacto.\n";
	
	archivo.close();
	
	cout << "? Proceso completado correctamente.\n";
	cout << "?? Revisa el archivo 'pasos.txt' para ver el procedimiento completo.\n";
	system("pause>null");
	main();
}

//5 comportamientofinal

void comportamiento_final(){
	int grado;
	double coeficientePrincipal;
	
	cout << "\n\n=== Comportamiento Final de un Polinomio ===" << endl;
	cout << "Ingrese el grado del polinomio: ";
	cin >> grado;
	
	cout << "Ingrese el coeficiente principal (el que acompaña al termino de mayor exponente): ";
	cin >> coeficientePrincipal;
	
	cout << "\nPolinomio tipo: P(x) = " << coeficientePrincipal << "x^" << grado << " + ...\n" << endl;
	
	// Determinar comportamiento
	if (grado % 2 == 0) { // Grado par
		if (coeficientePrincipal > 0) {
			cout << "Cuando x: + Infinito, P(x): + Infinito" << endl;
			cout << "Cuando x: - Infinito, P(x): + Infinito" << endl;
			cout << "El polinomio sube por ambos lados (forma de 'U')." << endl;
		} else {
			cout << "Cuando x: + Infinito, P(x): - Infinito" << endl;
			cout << "Cuando x: - Infinito, P(x): - Infinito" << endl;
			cout << "El polinomio baja por ambos lados (forma de 'n')." << endl;
		}
	} else { // Grado impar
		if (coeficientePrincipal > 0) {
			cout << "Cuando x: + Infinito, P(x): +Infinito" << endl;
			cout << "Cuando x: - Infinito, P(x): -8" << endl;
			cout << "El polinomio sube a la derecha y baja a la izquierda." << endl;
		} else {
			cout << "Cuando x: + Infinito, P(x): - Infinito" << endl;
			cout << "Cuando x: - Infinito, P(x): + Infinito" << endl;
			cout << "El polinomio baja a la derecha y sube a la izquierda." << endl;
		}
	}
	system("pause>null");
	main();	
}
