package dbDemoTest;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;

import java.sql.SQLException;

import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.DisplayName;
import org.junit.jupiter.api.Test;

import dbDemo.Employee;
import dbDemo.EmployeeDTO;

public class deleteTest {

	EmployeeDTO dto = null;
	
	@SuppressWarnings("static-access")
	@BeforeEach
	void init() {
		dto = new EmployeeDTO();
		dto.deleteFromEmployeeTable();
	}
	
	@Test
	void deleteFirst() throws SQLException {
		
		dto.save(new Employee("owen", "owen@hotmail.com", 15, "male", 23000L));
		
		try {
			dto.delete(1L);
		} catch (SQLException e) {
			// TODO Auto-generated catch block
			e.printStackTrace();
		}
		
		int i = dto.count();
		
		assertEquals(1, i, "Should be 1");
	}
	
	@Test
	@DisplayName("Test id < 1")
	void deleteIllegalIdArgument() {
		
		assertThrows(IllegalArgumentException.class, () -> {
			dto.delete(-1L);
		});
	}
}
