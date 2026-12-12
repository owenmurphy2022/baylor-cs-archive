package dbDemo;


import java.sql.*;
import java.util.HashSet;
import java.util.Set;
import java.util.Vector;

public class EmployeeDTO {
	private static final String DB_DRIVER = "org.apache.derby.jdbc.EmbeddedDriver";
	private static final String DB_CONNECTION = "jdbc:derby:ex1connect;";
	private static final String DB_USER = "";
	private static final String DB_PASSWORD = "";

	private Statement statement;
	private Connection dbConnection;
	
	public void createEmployeeTable() throws SQLException {
		dbConnection = null;
		statement = null;
		String createTableSQL = "CREATE TABLE EMPLOYEE(" + "ID BIGINT NOT NULL GENERATED ALWAYS AS IDENTITY (START WITH 1, INCREMENT BY 1), "
		+ "NAME VARCHAR(255) NOT NULL, " + "EMAIL VARCHAR(255) NOT NULL, " 
				+ "AGE INT NOT NULL, " + "GENDER VARCHAR(255) NOT NULL, " + "SALARY BIGINT NOT NULL)";
		
		try { 
			dbConnection = getDBConnection();
			statement = dbConnection.createStatement();
			//System.out.println(createTableSQL);
			// execute the SQL statement
			statement.execute(createTableSQL);
			System.out.println("Table \"employee\" is created!");
		} catch (SQLException e) {
			System.out.println(e.getMessage());
		} finally {
			if (statement != null) {
				statement.close();
			}
			if (dbConnection != null) {
				dbConnection.close();
			}
		}
	}
	
	private static Connection getDBConnection() {
		Connection dbConnection = null;
		try {
			Class.forName(DB_DRIVER);
		} catch (ClassNotFoundException e) {
			System.out.println(e.getMessage());
		}
		try {
			dbConnection = DriverManager.getConnection(DB_CONNECTION, DB_USER, DB_PASSWORD);
			return dbConnection;
		} catch (SQLException e) {
			System.out.println(e.getMessage());
		}
		return dbConnection;
	}
	
	public void save(Employee e) throws SQLException, NullPointerException {
		dbConnection = null;
		statement = null;
		
		if (e == null) {
			throw new NullPointerException();
		}
		
		try {
			dbConnection = getDBConnection();
			statement = dbConnection.createStatement();

			//String select = "SELECT ID FROM EMPLOYEE WHERE ID = " +  e.getId();
			//ResultSet rs = statement.executeQuery(select);
			if (e.getId() != null) {
			
				String query = "UPDATE EMPLOYEE SET NAME = \'" + e.getName() + "\', EMAIL = \'" +
						e.getEmail() + "\', AGE = " + e.getAge() + ", GENDER = \'" + e.getGender() +
						"\', SALARY = " + e.getSalary() + " WHERE ID = " + e.getId();
				statement.executeUpdate(query);
				System.out.println("Employee updated in Employee table.");
			} else {
				statement.executeUpdate("INSERT INTO EMPLOYEE(NAME, EMAIL, AGE, GENDER, SALARY) VALUES(" +
						"\'" + e.getName() + "\', \'" + e.getEmail() +
						"\', " + e.getAge() + ", \'" + e.getGender() + "\', " + e.getSalary() + ")");
			}
		} catch (SQLException exe) {
			System.out.println(exe.getMessage() + "\n" +
					exe.getCause().getMessage());
			System.out.println("Did not succeed: save");
		} finally {
			if (statement != null) {
				statement.close();
			}
			if (dbConnection != null) {
				dbConnection.close();
			}
		}
	}

	public Employee findById(Long id) throws SQLException {
		dbConnection = null;
		statement = null;
		Employee e = null;
		try {
			dbConnection = getDBConnection();
			statement = dbConnection.createStatement();

			String select = "SELECT ID, NAME, EMAIL, AGE, GENDER, SALARY FROM EMPLOYEE WHERE ID=" + id;

			// takes long and returns Employee instance with ID if exists
			ResultSet rs = statement.executeQuery(select);

			if (rs.next()) {
				e = new Employee();
				e.setId(rs.getLong("ID"));
				e.setName(rs.getString("NAME"));
				e.setEmail(rs.getString("EMAIL"));
				e.setAge(rs.getInt("AGE"));
				e.setGender(rs.getString("GENDER"));
				e.setSalary(rs.getLong("SALARY"));
				System.out.println("Employee found in Employee table.");
			}
			else {
				System.out.println("Employee not found in Employee table.");
			}
		} catch (SQLException exe) {
			System.out.println(exe.getMessage());
			System.out.println("Did not succeed: findById");
		} finally {
			if (statement != null) {
				statement.close();
			}
			if (dbConnection != null) {
				dbConnection.close();
			}
		}
		return e;
	}

	public void delete(Long id) throws SQLException, IllegalArgumentException {
		dbConnection = null;
		statement = null;
		
		if (id < 1) {
			throw new IllegalArgumentException();
		}
		
		try {
			dbConnection = getDBConnection();
			statement = dbConnection.createStatement();

			// takes long and returns Employee instance with ID if exists
			statement.executeUpdate("DELETE FROM EMPLOYEE WHERE ID = " + id);
			System.out.println("Employee removed from Employee table.");

		} catch (SQLException exe) {
			System.out.println(exe.getMessage());
			System.out.println("Did not succeed: delete");
		} finally {
			if (statement != null) {
				statement.close();
			}
			if (dbConnection != null) {
				dbConnection.close();
			}
		}
	}

	public Vector<Employee> findAll() throws SQLException {
		dbConnection = null;
		statement = null;

		// returns all employee
		Vector<Employee> employees = new Vector<Employee>();
		try {
			dbConnection = getDBConnection();
			statement = dbConnection.createStatement();


			ResultSet rs = statement.executeQuery("SELECT ID, NAME, EMAIL," +
					"AGE, GENDER, SALARY FROM EMPLOYEE");

			while (rs.next()) {
				Employee e = new Employee();
				e.setId(rs.getLong("ID"));
				e.setName(rs.getString("NAME"));
				e.setEmail(rs.getString("EMAIL"));
				e.setAge(rs.getInt("AGE"));
				e.setGender(rs.getString("GENDER"));
				e.setSalary(rs.getLong("SALARY"));
				System.out.println("Employee found in Employee table.");
				employees.add(e);
			}
			System.out.println("Found all Employees in the Employee table");

		} catch (SQLException exe) {
			System.out.println(exe.getMessage());
			System.out.println("Did not succeed: findAll");
		} finally {
			if (statement != null) {
				statement.close();
			}
			if (dbConnection != null) {
				dbConnection.close();
			}
		}
		return employees;
	}

	public int count() throws SQLException {
		dbConnection = null;
		statement = null;

		try {
			dbConnection = getDBConnection();
			statement = dbConnection.createStatement();

			// returns the total number of employees
			System.out.println("Employee count executed");
			
			ResultSet rs = statement.executeQuery("SELECT COUNT(DISTINCT ID) FROM EMPLOYEE");
			int rowIndex = 0;
			while (rs.next()) {
				rowIndex++;
			}
			return rowIndex;
			
			// return statement.executeQuery("SELECT COUNT(DISTINCT ID) FROM EMPLOYEE").getRow();


		} catch (SQLException exe) {
			System.out.println(exe.getMessage());
			System.out.println("Did not succeed: count");
		} finally {
			if (statement != null) {
				statement.close();
			}
			if (dbConnection != null) {
				dbConnection.close();
			}
		}
		return 0;
	}

	public Set<Employee> find(String query) throws  SQLException {
		dbConnection = null;
		statement = null;
		Set<Employee> employeeSet = new HashSet<Employee>();
		try {
			dbConnection = getDBConnection();
			statement = dbConnection.createStatement();

			// accepts a string parameter that contains arbitrary condition (e.g. "email like
			// "$gmail.com and salary < 1000'") and returns Employees set
			System.out.println("Employee count executed");
			ResultSet rs = statement.executeQuery("SELECT ID, NAME, EMAIL, AGE, GENDER, SALARY FROM EMPLOYEE WHERE " + query);

			if (rs != null) {
				while (rs.next()) {
					Employee e = new Employee();
					e.setId(rs.getLong("ID"));
					e.setName(rs.getString("NAME"));
					e.setEmail(rs.getString("EMAIL"));
					e.setAge(rs.getInt("AGE"));
					e.setGender(rs.getString("GENDER"));
					e.setSalary(rs.getLong("SALARY"));
					System.out.println("Employee found in Employee table.");
					employeeSet.add(e);
				}
				System.out.println("Employees matching query found in Employee table.");
			} else {
				System.out.println("No Employees returns from query.");
			}
		} catch (SQLException exe) {
			System.out.println(exe.getMessage());
			System.out.println("Did not succeed: count");
		} finally {
			if (statement != null) {
				statement.close();
			}
			if (dbConnection != null) {
				dbConnection.close();
			}
		}
		return employeeSet;
	}
	
	public static void deleteFromEmployeeTable() {
		Connection dbConnection = null;
		Statement statement = null;
		String deleteTableSQL = "DELETE FROM EMPLOYEE";
		
		try {
			dbConnection = getDBConnection();
			statement = dbConnection.createStatement();
			// System.out.println(deleteTableSQL);
			// execute SQL statement
			statement.execute(deleteTableSQL);
			System.out.println("Record deleted from EMPLOYEE table");
		} catch (SQLException e) {
			System.out.println(e.getMessage());
		} finally {
			if (statement != null) {
				try {
					statement.close();
				} catch (SQLException e) {
					// TODO Auto-generated catch block
					e.printStackTrace();
				}
			}
			if (dbConnection != null) {
				try {
					dbConnection.close();
				} catch (SQLException e) {
					// TODO Auto-generated catch block
					e.printStackTrace();
				}
			}
		}
	}
}
