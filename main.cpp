#include <iostream>
#include <pqxx/pqxx>
#include "Windows.h"

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);


    int event = 0;
    std::string last_name;
    std::string name;
    std::string email;
    std::string phone_number;
    int phoneid;
    int clientid;
    char answ;
    answ = 'n';

    try
    {
        pqxx::connection c(
            "host=localhost \
            port=5433 \
            dbname=postgres \
            user=postgres \
            password=123");
        
        c.prepare("insert_client", "INSERT INTO client(name, last_name, email) VALUES($1, $2, $3)");
        c.prepare("insert_phone", "INSERT INTO phone(number, clientid) VALUES($1,$2)");
        c.prepare("update_client", "UPDATE client SET name=$1, last_name= $2, email=$3 WHERE id=$4");
        std::cout << "Connection OK\n";



        while (event != 'q')
        {

            std::cout << "Выберите действие\n";
            std::cout << " \
                      0: Создать базу данных\n \
                      1: добавить нового клиента\n \
                      2: добавить номер телефона существующего клиента\n \
                      3: изменить данные клиента\n \
                      4: удалить номер телефона клиента\n \
                      5: удалить клиента\n \
                      6: найти клиента\n \
                      q: выйти из программы\n";
            std::cin >> event;
            if (event == 0) //0: Создать базу данных
            {     
                    pqxx::work tx{ c };
                    tx.exec("CREATE TABLE client( id SERIAL PRIMARY KEY, name varchar(80) NULL, last_name varchar(80) NULL, email varchar(80) NULL); CREATE TABLE phone(id SERIAL PRIMARY KEY, number varchar(80) null, clientid INTEGER NOT NULL REFERENCES client(id));");
                    tx.commit();
                    std::cout << "База данных создана.";
            }
             if (event == 1) //1: добавить нового клиента
            {
                std::cout << "Введите фамилию" << std::endl;
                std::cin >> last_name;
                std::cout << "Введите имя" << std::endl;
                std::cin >> name;
                std::cout << "Введите email" << std::endl;
                std::cin >> email;

                pqxx::work tx{ c };
                tx.exec_prepared("insert_client", name, last_name, email);
                tx.commit();

                std::cout << "Клиент " << last_name << " " << name << " с почтовым адресом " << email << " внесен в базу данных." << std::endl;
                std::cout << "Добавить номер телефона существующего клиента? (y/n)";
                std::cin >> answ;
                if (answ == 'y') event = 2;
                else event = 10;
            }
            if (event == 2) // 2: добавить номер телефона существующего клиента
            {
                if (answ == 'y')
                {
                    pqxx::work tx{ c };
                    clientid = tx.query_value<int>("SELECT id from client \
                                                where last_name = '" + last_name + "'\
                                                  and name = '" + name + "'\
                                                  and email = '" + email + "'");
                    tx.commit();
                }
                else
                {
                    std::cout << "Введите фамилию" << std::endl;
                    std::cin >> last_name;
                    std::cout << "Введите имя" << std::endl;
                    std::cin >> name;
                    std::cout << "Введите email" << std::endl;
                    std::cin >> email;

                    pqxx::work tx{ c };
                    for (auto [id, name, last_name, email] : tx.query<int, std::string, std::string, std::string>("\
                SELECT c.id, name, last_name, email \
                from client as c  \
                where last_name = '" + last_name + "' \
                        or name = '" + name + "' \
                        or email = '" + email + "'"))

                    {
                        std::cout << "Клиент: " << id << " " << last_name << " " << name << " " << email << ".\n";
                    }
                    tx.commit();
                    std::cout << "Введите номер клиента, которому нужно добавить номер телефона" << std::endl;
                    std::cin >> clientid;
                }

                std::cout << "Введите номер телефона клиента" << std::endl;
                std::cin >> phone_number;

                pqxx::work tx{ c };
                tx.exec_prepared("insert_phone", phone_number, clientid);
                tx.commit();

                std::cout << "Номер телефона " + phone_number << " добавлен." << std::endl;
                answ == 'n';
            }
            if (event == 3) //3: изменить данные клиента
            {
               {
                   /* std::cout << "Введите фамилию" << std::endl;
                    std::cin >> last_name;
                    std::cout << "Введите имя" << std::endl;
                    std::cin >> name;
                    std::cout << "Введите email" << std::endl;
                    std::cin >> email;
*/
                    pqxx::work tx{ c };
                    for (auto [id, name, last_name, email] : tx.query<int, std::string, std::string, std::string>("\
                SELECT id, name, last_name, email from client order by id"))  
                /*where last_name = '" + last_name + "' \
                        or name = '" + name + "' \
                        or email = '" + email + "'"))*/

                    {
                        std::cout << "Клиент: " << id << " " << last_name << " " << name << " " << email << ".\n";
                    }
                    tx.commit();
                }
                std::cout << "Введите номер клиента, данные которого хотите изменить." << std::endl;
                std::cin >> clientid;
                
                std::cout << "Введите корректную фамилию" << std::endl;
                std::cin >> last_name;
                std::cout << "Введите корректное имя" << std::endl;
                std::cin >> name;
                std::cout << "Введите корректный email" << std::endl;
                std::cin >> email;

                pqxx::work tx{ c };
                tx.exec_prepared("update_client", name, last_name, email, clientid);
                tx.commit();

                std::cout << "Данные " << name << " " << last_name << " изменены." << std::endl;
            }
            if (event == 4) //4: удалить номер телефона клиента
            {
                {
                    std::cout << "Введите фамилию" << std::endl;
                    std::cin >> last_name;
                    std::cout << "Введите имя" << std::endl;
                    std::cin >> name;
                    std::cout << "Введите email" << std::endl;
                    std::cin >> email;

                    pqxx::work tx{ c };
                    for (auto [id, name, last_name, email] : tx.query<int, std::string, std::string, std::string>("\
                SELECT c.id, name, last_name, email \
                from client as c  \
                where last_name = '" + last_name + "' \
                        or name = '" + name + "' \
                        or email = '" + email + "'"))

                    {
                        std::cout << "Клиент: " << id << " " << last_name << " " << name << " " << email << ".\n";
                    }
                    tx.commit();
                }
                std::cout << "Введите номер клиента, телефон которого хотите удалить." << std::endl;
                std::cin >> clientid;

                pqxx::work tx{ c };
                for (auto [phoneid, phone_number] : tx.query<int, std::string>("\
                SELECT id, number FROM phone WHERE clientid = " + std::to_string(clientid)))

                {
                    std::cout << "id: " << phoneid << " номер: " << phone_number << ".\n";
                }
                tx.commit();
                {
                    std::cout << "Введите id телефона, который хотите удалить." << std::endl;
                    std::cin >> phoneid;

                    pqxx::work tx{ c };
                    tx.exec("DELETE from phone where id =" + std::to_string(phoneid));
                    tx.commit();
                }
                std::cout << "Номер удален." << std::endl;
            }
            if (event == 5) //5: удалить клиента
            {

                {
                    std::cout << "Введите фамилию" << std::endl;
                    std::cin >> last_name;
                    std::cout << "Введите имя" << std::endl;
                    std::cin >> name;
                    std::cout << "Введите email" << std::endl;
                    std::cin >> email;

                    pqxx::work tx{ c };
                    for (auto [id, name, last_name, email] : tx.query<int, std::string, std::string, std::string>("\
                SELECT c.id, name, last_name, email \
                from client as c  \
                where last_name = '" + last_name + "' \
                        or name = '" + name + "' \
                        or email = '" + email + "'"))

                    {
                        std::cout << "Клиент: " << id << " " << last_name << " " << name << " " << email << ".\n";
                    }
                    tx.commit();
                }
                std::cout << "Введите номер клиента, которого хотите удалить." << std::endl;
                std::cin >> clientid;

                {
                    pqxx::work tx{ c };
                    tx.exec("DELETE from phone where clientid =" + std::to_string(clientid));
                    tx.commit();
                    std::cout << "Номера телефонов клиента удалены." << std::endl;
                }
                {
                    pqxx::work tx{ c };
                    tx.exec("DELETE from client where id =" + std::to_string(clientid));
                    tx.commit();
                    std::cout << "Клиент удален." << std::endl;
                }
            }
            if (event == 6) //6: найти клиента
            {
                std::cout << "Введите фамилию" << std::endl;
                std::cin >> last_name;
                std::cout << "Введите имя" << std::endl;
                std::cin >> name;
                std::cout << "Введите email" << std::endl;
                std::cin >> email;
                std::cout << "Введите номер телефона" << std::endl;
                std::cin >> phone_number;

                pqxx::work tx{ c };
                for (auto [id, name, last_name, email] : tx.query<int, std::string, std::string,  std::string>("\
                SELECT c.id, name, last_name, email \
                from client as c left join phone as p on c.id= p.clientid\
                where last_name = '" + last_name + "' \
                        or name = '" + name + "' \
                        or email = '" + email + "' \
                        or number = '" + phone_number + "'"))
                {
                    std::cout << "Клиент: " << id << " " << last_name << " " << name << " " << email <<".\n";
                }

            }
        }
    }
    catch (pqxx::sql_error e)
    {
        std::cout << e.what() << std::endl;
    }
    catch (std::exception e)
    {
        std::cout << e.what() << std::endl;
    }

    return 0;
}