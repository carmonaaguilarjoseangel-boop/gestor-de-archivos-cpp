#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>

struct Producto {
	std::string nombre;
	double precio;
	int stock;
};

bool existeProducto(std::vector<Producto*>& inventario, const std::string& nombre) {

	for(const auto* inv : inventario) {
		if(inv != nullptr && inv->nombre == nombre) {
			return true;
		}
	}
	return false;
}

void agregar(std::vector<Producto*> &inventario) {
	
	/*cramndo variables temporales para evitar
	 * futuros errores*/
	std::string nombreTemporal;
	double precioTemporal;
	int stockTemporal;
	
	//evitamos poner delete en cada if
	while(true) {
		std::cout << "Nombre del producto: ";
		std::getline(std::cin, nombreTemporal);

		if(nombreTemporal.empty()) {
			std::cout << "Error: nombre vacui, vuelva a intentar\n";
			continue;
		}

		if(nombreTemporal.size() > 20) {
			std::cout << "Error: nombre muy largo\n";
			continue;
		}

		if(existeProducto(inventario, nombreTemporal)) {
			std::cout << "Error: Producto existente\n";
			continue;
		}
		break;
	}
	while(true) {
		std::cout << "Precio del producto: ";
		if(std::cin >> precioTemporal) {
			if(precioTemporal > 0) {
				break;	
			} else {
				std::cout << "Error: no se aceptan precios con 0.\n";
			}
		} else {
			std::cout<< "Error: no se aceptan letras\n";
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		}
	}
	while(true) {
		std::cout << "Cuanto stock tiene el producto: ";
		if(std::cin >> stockTemporal) {
			if(stockTemporal >= 0) {
				break;
			} else {
				std::cout << "Error: numeros negativos'n";
			}
		} else {
			std::cout << "Error: no se aceptan letra\n";
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		}
	}

	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

	Producto* p = new Producto;
	p->nombre = nombreTemporal;
	p->precio = precioTemporal;
	p->stock = stockTemporal; 
	inventario.push_back(p);

	std::cout << "Producto guardado correctamente\n";
}

void mostrarProducto(const Producto* p) {

	std::cout << std::left << std::setw(20) << p->nombre << " | ";
	std::cout << std::right << std::setw(10) << std::fixed << std::setprecision(2) << p->precio << " | ";

	if(p->stock != 0) {
		std::cout << std::right << std::setw(10) << p->stock << " |\n";	
	} else {
		std::cout << std::left << std::setw(10) << "sin stock  |\n";
	}
}

void mostrarTodo(std::vector<Producto*> &inventario) {
	if(inventario.empty()) {
		std::cout << "Nada registrado todavia\n";
		return;
	}
	
	std::cout<< "Nombre               |Precio      |Stock       |\n";
	std::cout << "---------------------+------------+------------+\n";

	for(const auto* inv: inventario ) {
		mostrarProducto(inv);
	}
}

void agregarStock(Producto* p) {
 	int masStock;
	
	while(true) {
		std::cout << "Cuanto stock desea renovar: ";
		if(!(std::cin >> masStock)) {
			std::cout << "Error: caracter no numerico.\n";
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			continue;
		}	
		
		if(masStock <= 0) {
			std::cout << "Error: La cantidad a renovar debe ser mayor a 0.\n";
			continue;
		}

		p->stock += masStock;
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		std::cout << "Se gurado el producto correctamente\n";
		break;
	}
}

void quitarStock(Producto* p) {
	int menosStock;

	while(true) {
		std::cout << "Cuanto desea quitar del producto\n";
		if(!(std::cin >> menosStock)) {
			std::cout << "Error: caracter no numerico.\n";
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			continue;
		}

		if(menosStock <= 0) {
			std::cout << "Error: La cantidad a quitar debe ser mayor a 0.\n";
			continue;
		}

		if(menosStock > p->stock) {
			std::cout << "Error: No se puede quitar mas de lo que hay en stock.\n";
			continue;
		}

		p->stock -= menosStock;
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		std::cout << "Se quito el producto correctamente.\n";
		break;
	}	
}

void actualizarPrecio(Producto* p, double nuevoPrecio) {

	if(nuevoPrecio > 0) {
		p->precio = nuevoPrecio;
	}	
	
}

void subMenu(Producto* p) {
	int opcion2;

	std::cout << "====ACTUALIZAR====\n";
	std::cout << "1. Agregar mas stock\n";
	std::cout << "2. Quitar stock\n";
	std::cout << "3. Actualizar precio\n";
	std::cout << "4. Volver\n";
	std::cin >> opcion2;
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	
	while(opcion2) {
		if(opcion2 == 1) {
			agregarStock(p);
			std::cout << "Stock actualizado Volviendo...\n";
			return;
		} else if(opcion2 == 2) {
			quitarStock(p);
			std::cout << "Stock retirado Volviendo...\n";
			return;
		} else if(opcion2 == 3) {
			double nuevoPrecio;

			while(true) {
				std::cout << "NUevo precio del producto: ";
				if(std::cin >> nuevoPrecio) {
					break;
				} else {
					std::cout << "Error: Ingrese un número válido mayor a 0.\n";
					std::cin.clear();
					std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
				}
			}
			actualizarPrecio(p, nuevoPrecio);
			std::cout << "Precio actualizado, volviendo...\n";
			return;
		} else if(opcion2 == 4) {
			std::cout << "Volviendo al menu...";
			return;
		} else {
			std::cout << "Error: opcion no valida\n";
		}
	}
}

void actualizarProducto(std::vector<Producto*> &inventario) {
	std::string nombreTemporal2;
	Producto* productoEncontrado = nullptr;

	std::cout<< "Nombre del producto que desea actualizar: ";
	std::getline(std::cin, nombreTemporal2);

	for(auto* inv : inventario) {
		if(inv != nullptr && inv->nombre == nombreTemporal2) {
			productoEncontrado = inv;
			break;
		}
	}	

	if(productoEncontrado == nullptr) {
		std::cout << "Error: el producto no existe\n";
		return;
	}

	subMenu(productoEncontrado);
		
}

bool vender(Producto* p, int unidades) {
	if(p == nullptr) {
		std::cout << "Error: no hay nada en el inventario\n";
		return false;
	}

	if(unidades <= 0) {
		std::cout << "Error: no se puede menos de 0.\n";
		return false;
	}

	if(unidades > p->stock) {
		std::cout << "Error: no puede ser mayor al stock actual\n";
		return false;
	}
	
	p->stock -= unidades;
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	std::cout << "Se Vendio correctamente\n";
	return true;
}

void menu(std::vector<Producto*> &inventario) {
	int opcion;

	do{
		std::cout << "====MENU====\n";
		std::cout << "1.  Agregar producto\n";
		std::cout << "2. Mostrar productos\n";
		std::cout << "3. Actualizar un Producto\n";
		std::cout << "4. Vender\n";
		std::cout << "5. Salir\n";
		std::cout << "Elija una opcion\n";
		std::cin >> opcion;
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

		switch(opcion) {
			case 1:
				agregar(inventario);
				break;
			case 2:
				mostrarTodo(inventario);
				break;
			case 3:
				actualizarProducto(inventario);
				break;
			case 4: {
					std::string nombreTemporal3;
					Producto* productoEncontrado = nullptr;
					
					std::cout<< "Nombre del producto: ";
				       	std::getline(std::cin, nombreTemporal3);	

					for(auto* inv : inventario) {
						if(inv != nullptr && inv->nombre == nombreTemporal3) {
							productoEncontrado = inv;
							break;
						}
					}

					if(productoEncontrado == nullptr) {
						std::cout << "Error: no hay nada en el inventario\n";
						break;
					}

					int unidades;
					std::cout << "Cuantas unidades desea vender: ";
					std::cin >> unidades;
					std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
					
					if(vender(productoEncontrado, unidades)) {
						std::cout<< "venta realizada con exito\n";
					} else {
						std::cout << "La venta no se pudo realizar\n";
					}
					break;
				}
				break;
			case 5:
				std::cout << "Saliendo del sistema...\n";
				break;
			default:
				std::cout << "Error: opcion no valida\n";
				break;
		}

	}while(opcion != 5);
}
int main() {
	std::vector<Producto*> inventario;

	menu(inventario);

	for(auto* p : inventario) {
		delete p;
	}
	return 0;
}
